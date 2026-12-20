"""Encode unlooped T4 PC sound sources as native loose Xbox 360 SDNS streams.

The local XDK worker supplies XMA2 packets, not RIFF data. Each 4 KiB block has a
big-endian cumulative seek entry. The seek table ends with the first page, as in the retail streams.
"""
from __future__ import annotations

import hashlib
import io
import os
from pathlib import Path
import struct
import subprocess
import tempfile


def require(test, message):
    if not test:
        raise ValueError(message)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def decode(wave, rate):
    """PCM, MS ADPCM or XWMA file contents -> (source Hz, channels, interleaved 16-bit samples at `rate`)."""
    import av
    out = bytearray()
    try:
        with av.open(io.BytesIO(wave)) as source:
            stream = source.streams.audio[0]
            context = stream.codec_context
            hz, channels = context.sample_rate, context.channels
            require(channels in (1, 2) and hz, "unsupported sound format")
            resampler = av.AudioResampler(format="s16", layout=context.layout, rate=rate)
            def take(frames):
                for f in frames:
                    out.extend(bytes(f.planes[0])[:f.samples * channels * 2])
            for frame in source.decode(stream):
                take(resampler.resample(frame))
            take(resampler.resample(None))
    except (av.FFmpegError, IndexError) as e:
        raise ValueError(f"decoder: {e}") from None
    require(out, "decoder: no samples")
    return hz, channels, bytes(out)


def game_pcm(wave, rate):
    """A sound made by the PC tools. Its header states the exact length."""
    offset = wave.find(b"SNDS", 12, 2060)
    require(wave[:4] == b"RIFF" and wave[8:12] in (b"WAVE", b"XWMA") and offset >= 12,
            "Missing PC sound metadata")
    source_hz, channels, samples = struct.unpack_from("<3I", wave, offset + 8)
    require(channels in (1, 2) and samples and 8000 <= source_hz <= 64000, "Invalid PC format")
    hz, count, pcm = decode(wave, rate)
    require((hz, count) == (source_hz, channels), "Sound header does not match its data")
    expected = (samples * rate + source_hz // 2) // source_hz
    require(abs(len(pcm) // (2 * channels) - expected) <= 12288, "Unexpected decoded length")
    pcm = pcm[:expected * channels * 2]
    require(0 < len(pcm) <= 256 << 20, "Unsupported stream length")
    return struct.pack("<4I", len(pcm), channels, rate, 0) + pcm


def encode_batch(inputs, encoder, cache, put):
    data = b"".join(inputs)
    key = digest(encoder.read_bytes() + data)
    dest = cache / (key + ".xma2")
    require(dest.resolve() == dest, dest)
    if not dest.exists():
        with tempfile.TemporaryDirectory(dir=cache) as name:
            directory = Path(name)
            (directory / "pcm.jobs").write_bytes(data)
            env = os.environ.copy()
            cmd = [str(encoder)]
            if os.name != "nt" and encoder.suffix.lower() == ".exe":
                cmd = ["wine", "Z:" + str(encoder).replace("/", "\\")]
                env.update(WINEDEBUG="-all", WINEPREFIX=str(Path.home()/".wine-oat"))
            result = subprocess.run(cmd, env=env, cwd=directory, timeout=240, capture_output=True)
            require(result.returncode == 0, f"XMA2 worker failed {result.returncode}: {result.stderr[-280:]}")
            put(dest, (directory / "xma.result").read_bytes())
    buf = dest.read_bytes()
    cursor = 0
    for pcm in inputs:
        status, f, s, n = struct.unpack_from("<4I", buf, cursor)
        cursor += 16
        require(status == 0 and f == 52 and 0 < s and not s % 4 and n and not n % 2048,
                f"Unexpected XMA2 result {status:x} {f} {s} {n}")
        fmt, seek, payload = buf[cursor:cursor+f], buf[cursor+f:cursor+f+s], buf[cursor+f+s:cursor+f+s+n]
        cursor += f+s+n
        require(len(payload) == n, "Short XMA2 packets")
        size, channels, rate, loop = struct.unpack_from("<4I", pcm)
        require(struct.unpack_from("<HHI", fmt) == (0x166, channels, rate) and not loop, fmt.hex())
        encoded, block, start, length, lb, ll, lc, version, count = struct.unpack_from("<6IBBH", fmt, 24)
        require(not lb and not ll and not lc and block == 4096 and count == (n+4095)//4096 and
                count * 4 == s and length == size//(channels*2) and start+length <= encoded, fmt.hex())
        ticks = [0]
        for offset in range(0, n, block):
            chunk = payload[offset:offset+block]
            frames = sum(chunk[i] >> 2 for i in range(0, len(chunk), 2048) if chunk[i+3] != 255)
            ticks.append(ticks[-1] + frames * 512)
        native = struct.pack(f">{count}I", *ticks[1:])
        require(ticks[-1] == encoded and seek in (native, struct.pack(f"<{count}I", *ticks[1:])),
                f"Invalid XMA2 seek table {encoded} {ticks[-1]} {seek[:12].hex()}")
        head = struct.pack(">4s7I", b"SDNS", 0, rate, channels, length, n, 0, 0)
        yield (head+native)[:4096].ljust(4096, b"\0") + payload, fmt, pcm
    require(cursor == len(buf), "Unexpected worker trailer")
