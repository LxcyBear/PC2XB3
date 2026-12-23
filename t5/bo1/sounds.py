"""Sounds of Black Ops sound banks, PC to Xbox 360.

A bank is the same on both platforms except for its audio. The PC has xWMA and MS ADPCM, the console XMA2.
- A sound the stock console zones or sound packs have is taken from there. Streamed ones are 24-byte records that
  give the sound's place in the game's pack: size, frames, pack number and entry, rate, channels, looping.
- Any other sound is decoded and encoded to XMA2. That needs the Xbox 360 SDK's encoder. Without it these sounds are
  silent. Those the PC streams, and long ones, go in a pack of the map's own, <map>_snd.all.pak. The game opens it for
  the zone's pack index record, as it does for the downloadable maps.
"""
import hashlib
import io
import os
import struct
import subprocess
import tempfile
import zipfile
import zlib
from base64 import b85decode
from concurrent.futures import ThreadPoolExecutor
from dataclasses import replace
from pathlib import Path
from .graph import KINDS, Ref, Span, require

PCM16, XMA, ADPCM, WMA = 0, 4, 6, 7
RATE = 48000                    # every stock console sound is at or very near it
HEADER = 2096                   # of a sound in an iwd: the same record a zone has, padded
XMA_BLOCK, XMA_BUFFER = 8192, 131072
LOADED, STREAMED = 1, 2
ALIAS, ALIAS_FILE, ALIAS_FLAGS = 84, 16, 20      # size of an alias, and where its sound and flags are
MAP_PACK = 3                    # the number of a pack that a zone brings. Its .english.pak is number 6
STREAM_FROM = 512 << 10         # console bytes from which a sound the PC keeps in memory is streamed
LOADED_SOUNDS = 14 << 20        # bytes of sounds kept in memory, as in the stock zombie maps. Beyond it the longest are streamed
SECTOR = 2048
ADPCM_COEFFICIENTS = (256, 0, 512, -256, 0, 0, 192, 64, 240, 0, 460, -208, 392, -232)
WMA_BYTE_RATES = (4000, 6000, 8000, 12000, 20000, 24000)
# How far a console version's length may be from the PC one: stock sounds were trimmed and resampled a little.
SLACK, SLACK_SECONDS = 0.08, 0.1


def stem(name):
    """A sound's name without its platform's extension (.wav, .xm4)."""
    return name.lower().replace('/', '\\').rsplit('.', 1)[0]


def riff(form, *chunks):
    body = b''.join(k + struct.pack('<I', len(v)) + v + b'\0' * (len(v) & 1) for k, v in chunks)
    return b'RIFF' + struct.pack('<I', 4 + len(body)) + form + body


def length(fmt, channels, size):
    """Frames of an ADPCM sound that does not say how long it is, as some made by the mod tools don't. Otherwise 0."""
    return size // (262 * channels) * 512 if fmt == ADPCM and channels in (1, 2) else 0


def container(fmt, rate, channels, frames, data, seek):
    """The raw audio data of a PC sound as a file that decoders read."""
    if fmt == PCM16:
        return riff(b'WAVE', (b'fmt ', struct.pack('<HHIIHH', 1, channels, rate, 2*channels*rate, 2*channels, 16)), (b'data', data))
    if fmt == ADPCM:        # blocks of 512 frames
        block = 262 * channels
        head = struct.pack('<HHIIHHHHH14h', 2, channels, rate, rate * block // 512, block, 4, 32, 512, 7, *ADPCM_COEFFICIENTS)
        return riff(b'WAVE', (b'fmt ', head), (b'data', data))
    require(fmt == WMA and seek and len(data) % len(seek) == 0, ('sound format', fmt, len(data), len(seek)))
    wanted = len(data) * rate / max(frames, 1)
    byte_rates = sorted(WMA_BYTE_RATES, key=lambda r: abs(r - wanted))
    head = struct.pack('<HHIIHHH', 0x161, channels, rate, byte_rates[0], len(data) // len(seek), 16, 0)
    return riff(b'XWMA', (b'fmt ', head), (b'dpds', struct.pack(f'<{len(seek)}I', *seek)), (b'data', data))


def decode(fmt, rate, channels, frames, data, seek=()):
    """16-bit samples at 48 kHz, exactly as long as the sound says it is."""
    import av
    frames = frames or length(fmt, channels, len(data))
    out = bytearray()
    layout = 'stereo' if channels == 2 else 'mono'
    # A byte rate the decoder refuses is not the sound's own: try the others.
    tries = [container(fmt, rate, channels, frames, data, seek)]
    if fmt == WMA:
        at = tries[0].index(b'fmt ') + 16
        tries += [tries[0][:at] + struct.pack('<I', r) + tries[0][at+4:] for r in WMA_BYTE_RATES]
    for n, blob in enumerate(tries):
        try:
            with av.open(io.BytesIO(blob)) as source:
                resample = av.AudioResampler(format='s16', layout=layout, rate=RATE)

                def take(got):
                    for f in got: out.extend(bytes(f.planes[0])[:f.samples * 2 * channels])
                for frame in source.decode(audio=0): take(resample.resample(frame))
                take(resample.resample(None))
            break
        except av.FFmpegError as e:
            out.clear()
            if n == len(tries) - 1: raise ValueError(f'decoder: {e}') from None
    require(out, 'decoder: no samples')
    want = max(1, (frames * RATE + rate // 2) // rate) * 2 * channels if frames else len(out)
    require(abs(len(out) - want) <= 2 * channels * 8192, ('decoded length', len(out), want))
    return bytes(out[:want].ljust(want, b'\0'))


def packed(result):
    """The encoder's answer for one sound: (its XMA2 data, frames after each 8 KB block)."""
    status, f, s, n = struct.unpack_from('<4I', result)
    require(status == 0 and f == 52 and n and n % 2048 == 0, ('XMA encoder', hex(status), f, n))
    data = result[16+f+s:16+f+s+n]
    ticks, total = [], 0
    for at in range(0, n, XMA_BLOCK):
        block = data[at:at+XMA_BLOCK]
        total += 512 * sum(block[i] >> 2 for i in range(0, len(block), 2048) if block[i+3] != 255)
        ticks.append(total)
    require(total == struct.unpack_from('<I', result, 16 + 24)[0], 'XMA2 frame count')
    return data, ticks


# A few milliseconds of nothing, for sounds that cannot be had.
SILENCE = 'c-muNVE_XYAO<rz7#PwR85tUOGccU8W@KPu5MWSZV1&rA0kHx^Jp)u9gv|(+<N>N<DE`CTz`)p``;UQvhw=OeE(ZqI|D#|OjDk@x3P!;w7`6Za6sqZ?'


class SoundSource:
    def __init__(self, encoder=None, cache=None, archives=(), game=None, workers=4):
        """encoder: the XMA2 stream encoder, cache: folder for encoded sounds, archives: the map's .iwd files,
        game: the PC game's main folder."""
        self.encoder = Path(encoder) if encoder and Path(encoder).is_file() else None
        self.cache = Path(cache) if cache else None
        self.workers = workers
        self.own = self.index(archives)
        self.game = self.index(sorted(Path(game).glob('*.iwd'), reverse=True) if game else ())
        self.stock, self.packs = {}, {}
        self.plan = {}            # PC sound record -> its console record
        self.log = {}
        self.silent = []
        self.pack_data, self.pack_at = [], {}     # sounds of the map's own pack

    @staticmethod
    def index(archives):
        out = {}
        for a in archives:
            with zipfile.ZipFile(a) as z:
                for n in z.namelist():
                    if n.lower().endswith('.wav'): out.setdefault(stem(n), (Path(a), n))
        return out

    def add_stock(self, zone):
        """Learn the sounds of a stock console zone. Only the packs on the game disc (0 and 1) are used."""
        for a in zone.assets:
            if KINDS[a.kind] != 'sound' or a.external: continue
            self.packs.setdefault(a.name.rsplit('.', 1)[-1].lower(), bytes(a.header.data[16:24]))
            for f in self.files(a):
                s = f.refs[0].target
                if s.typ == 'StreamedSound' and s.data[16] > 1: continue
                self.stock.setdefault(stem(s.string(0).decode('latin1')), s)

    @staticmethod
    def files(bank):
        """The SoundFile records of a bank."""
        out, seen, todo = [], set(), [bank.header]
        while todo:
            s = todo.pop()
            if id(s) in seen or not isinstance(s, Span): continue
            seen.add(id(s))
            if s.typ == 'SoundFile':
                if s.refs: out.append(s)
            else: todo.extend(r.target for r in s.refs)
        return out

    def count(self, what): self.log[what] = self.log.get(what, 0) + 1

    def read(self, src):
        with zipfile.ZipFile(src[0]) as z: b = z.read(src[1])
        require(len(b) > HEADER, 'short sound file')
        v = struct.unpack_from('<14I', b)
        require(v[0] == 1 and v[4] == HEADER, 'sound file header')
        n = v[10]
        return v[7], v[2], v[3], v[1], b[HEADER:HEADER+v[12]], struct.unpack_from(f'<{n}I', b, 56) if n else (), v[9]

    def source(self, s):
        """(format, rate, channels, frames, data, seek table, flags) of a PC sound record, or None."""
        name = stem(s.string(0).decode('latin1'))
        src = self.own.get(name)
        if s.typ == 'LoadedSound':
            v = struct.unpack('<15I', bytes(s.data))[1:]
            kids = {r.at: bytes(r.target.data) for r in s.refs if r.at in (48, 56) and r.target.data is not None}
            if kids.get(56):
                seek = kids.get(48, b'')
                return v[7], v[2], v[3], v[1], kids[56], struct.unpack(f'<{len(seek)//4}I', seek), v[9]
        src = src or self.game.get(name)
        return self.read(src) if src else None

    def same(self, s, x):
        """Whether the stock console sound x is the PC sound s, and not another one the author gave its name."""
        if stem(s.string(0).decode('latin1')) in self.own: return False
        if s.typ != 'LoadedSound': return True
        v = struct.unpack_from('<13I', s.data, 4)
        pc = v[1] or length(v[7], v[3], v[12]), v[2]
        if x.typ == 'LoadedSound': xb = struct.unpack_from('>2I', x.data, 8)
        else: xb = struct.unpack_from('>I', x.data, 12)[0], struct.unpack_from('>H', x.data, 20)[0]
        a, b = pc[0] / max(pc[1], 1), xb[0] / max(xb[1], 1)
        return abs(a - b) <= SLACK * a + SLACK_SECONDS

    def add_banks(self, banks):
        """Decide on the console record of every sound in the PC banks, and encode those that need it."""
        waiting, copies = [], {}        # copies: PC record of a sound that has a stock one -> bytes that keeps in memory
        for bank in banks:
            for f in self.files(bank):
                s = f.refs[0].target
                if s in self.plan or s.typ not in ('LoadedSound', 'StreamedSound'): continue
                x = self.stock.get(stem(s.string(0).decode('latin1')))
                if x is not None and self.same(s, x):
                    # A copy: every record of the bank keeps its own, as on the PC.
                    self.plan[s] = replace(x, refs=[replace(r, target=replace(r.target)) for r in x.refs])
                    if x.typ == 'LoadedSound': copies[s] = sum(r.target.size for r in x.refs if r.at == 56)
                    self.count('sounds from the stock game'); continue
                waiting.append(s)

        def prepare(s):
            try:
                src = self.source(s)
                if src is None: return s, None, 'not found'
                fmt, rate, channels, frames, data, seek, flags = src
                require(channels in (1, 2) and rate, ('channels', channels, rate))
                key = hashlib.sha256(struct.pack('<4I', fmt, rate, channels, frames) + data).hexdigest()
                return s, (key, channels, flags & 1, None if self.cached(key) else decode(fmt, rate, channels, frames, data, seek)), None
            except (ValueError, struct.error, zipfile.BadZipFile, KeyError) as e:
                return s, None, str(e)
        if self.encoder is None:
            for s in waiting: self.plan[s] = self.silence(s, 'no encoder')
            return

        def encoded(sounds):
            with ThreadPoolExecutor(self.workers) as pool: ready = list(pool.map(prepare, sounds))
            jobs = {}
            for s, job, _ in ready:
                if job and job[3] is not None: jobs.setdefault(job[0], (job[1], job[3]))
            self.encode(jobs)
            return ready
        ready = encoded(waiting)
        # Short sounds start at once only from memory, so the longest go first.
        sizes = sorted([*copies.values(), *(len(self.cached(job[0])[1]) for s, job, _ in ready if job and s.typ == 'LoadedSound')])
        room, limit = LOADED_SOUNDS, STREAM_FROM
        for n in sizes:
            room -= n
            if room < 0:
                limit = min(limit, n)
                # Stock sounds are streamed as the PC's version of them, from the map's own pack.
                for s, job, why in encoded([s for s, n in copies.items() if n >= limit]):
                    if job is None: continue
                    key, channels, loop, _ = job
                    self.plan[s] = self.streamed(s, key, channels, loop, *self.cached(key)[:2]); self.count('streamed from its own pack')
                break
        for s, job, why in ready:
            if job is None: self.plan[s] = self.silence(s, why); continue
            key, channels, loop, _ = job
            frames, data, ticks = self.cached(key)
            self.count("the map's own sounds")
            if s.typ == 'StreamedSound' or len(data) >= limit:
                self.plan[s] = self.streamed(s, key, channels, loop, frames, data); self.count('streamed from its own pack')
            else: self.plan[s] = self.record(s, channels, loop, frames, data, ticks)

    # ---- encoding
    def cached(self, key):
        f = self.cache/(key + '-8k.xma')
        if not f.is_file(): return None
        b = f.read_bytes(); frames, = struct.unpack_from('<I', b)
        return (frames, *packed(b[4:]))

    def encode(self, jobs):
        """Encode {key: (channels, samples)} with a few encoders at once, each on its own batch."""
        jobs = sorted(jobs.items(), key=lambda j: -len(j[1][1]))
        batches = [b for b in (jobs[i::self.workers] for i in range(self.workers)) if b]

        def work(batch):
            with tempfile.TemporaryDirectory(dir=self.cache) as d:
                with open(Path(d)/'pcm.jobs', 'wb') as f:
                    for _, (channels, pcm) in batch: f.write(struct.pack('<4I', len(pcm), channels, RATE, 0) + pcm)
                cmd, env = [str(self.encoder.resolve())], dict(os.environ)
                if os.name != 'nt':
                    cmd.insert(0, 'wine'); env.update(WINEDEBUG='-all', WINEPREFIX=str(Path.home()/'.wine-oat'))
                r = subprocess.run(cmd, cwd=d, env=env, capture_output=True, timeout=900)
                require(r.returncode == 0, ('XMA encoder', r.returncode))
                out = (Path(d)/'xma.result').read_bytes()
            at = 0
            for key, (channels, pcm) in batch:
                _, f, s, n = struct.unpack_from('<4I', out, at); one = out[at:at+16+f+s+n]; at += len(one)
                packed(one)
                part = self.cache/(key + '.part'); part.write_bytes(struct.pack('<I', len(pcm) // (2*channels)) + one)
                part.replace(self.cache/(key + '-8k.xma'))
            require(at == len(out), 'XMA encoder output')
        if batches:
            self.cache.mkdir(parents=True, exist_ok=True)
            with ThreadPoolExecutor(len(batches)) as pool: list(pool.map(work, batches))

    @staticmethod
    def name(s):
        """The name record of a PC sound, with the console's extension."""
        name = s.string(0)
        name = (name[:-4] if name.lower().endswith(b'.wav') else name) + b'.xm4\0'
        return replace(next(r.target for r in s.refs if r.at == 0), data=name, size=len(name), count=len(name), refs=[], owner=None)

    def streamed(self, s, key, channels, loop, frames, data):
        """A console StreamedSound in the map's own pack, in place of the PC record s."""
        if key not in self.pack_at: self.pack_at[key] = len(self.pack_data); self.pack_data.append(data)
        head = struct.pack('>4I', 0xffffffff, 0, len(data), frames) + \
            struct.pack('>IHBB', MAP_PACK << 24 | self.pack_at[key], RATE, channels, loop)
        return Span('StreamedSound', s.block, 4, 1, 24, 24, head, refs=[Ref(0, self.name(s))])

    def record(self, s, channels, loop, frames, data, ticks):
        """A console LoadedSound that takes the place of the PC record s."""
        text = self.name(s)
        seek = struct.pack(f'<{len(ticks)}I', *ticks)      # little-endian on the console too
        head = struct.pack('>15I', 0xffffffff, 1, frames, RATE, channels, XMA_BLOCK, XMA_BLOCK, XMA_BUFFER, XMA,
                           3 if channels == 2 else 1, loop, len(ticks), 0xffffffff, len(data), 0xffffffff)
        return Span('LoadedSound', s.block, 4, 1, 60, 60, head, refs=[
            Ref(0, text), Ref(48, Span('unsigned int', s.block, 4, len(ticks), 4, len(seek), seek)),
            Ref(56, Span('snd_align_char', 6, 2048, len(data), 1, len(data), data))])

    def silence(self, s, why):
        self.silent.append((s.string(0).decode('latin1'), why))
        frames, data, ticks = silent()
        return self.record(s, 1, 0, frames, data, ticks)

    # ---- called by the converter
    def convert(self, s):
        x = self.plan.get(s)
        require(x is not None, ('sound without a plan', s))
        return x

    def file(self, s, data):
        """A SoundFile's console bytes: its type follows the record that was chosen."""
        if s.refs:
            x = self.convert(s.refs[0].target); data = bytearray(data); data[4] = LOADED if x.typ == 'LoadedSound' else STREAMED
        return bytes(data)

    def aliases(self, s, data):
        """An alias array's console bytes. Each alias repeats its sound's type in two bits of its flags, and the game
        goes by that: if the two differ it takes one kind of record for the other and crashes."""
        data = bytearray(data)
        for r in s.refs:
            if r.at is None or r.at % ALIAS != ALIAS_FILE or not r.target.refs: continue
            x, at = self.convert(r.target.refs[0].target), r.at - ALIAS_FILE + ALIAS_FLAGS
            flags, = struct.unpack_from('>I', data, at)
            struct.pack_into('>I', data, at, flags & ~(3 << 14) | (LOADED if x.typ == 'LoadedSound' else STREAMED) << 14)
        return bytes(data)

    def pack(self, bank, data):
        """A bank's console bytes: which of the game's packs it streams from, as in the stock banks."""
        kind = bank.rsplit('.', 1)[-1].lower()
        pack = self.packs.get(kind) or self.packs.get('all')
        require(pack is not None, 'no stock sound bank')
        return bytes(data[:16]) + pack + bytes(data[24:])


def pack_file(entries):
    """A sound pack: a header, the sector each entry starts at, then the entries in whole sectors."""
    first = (28 + 4 * len(entries) + SECTOR - 1) // SECTOR
    at, starts = first, []
    for e in entries: require(len(e) % SECTOR == 0, 'pack entry'); starts.append(at); at += len(e) // SECTOR
    stamp = zlib.crc32(b''.join(entries))        # the stock ones have their build time. This one names the content
    head = struct.pack(f'>7I{len(starts)}I', 0x70616b32, stamp, 0, len(entries), SECTOR, first * SECTOR, 0, *starts)
    return head.ljust(first * SECTOR, b'\0') + b''.join(entries)


def silent():
    b = zlib.decompress(b85decode(SILENCE)); frames, = struct.unpack_from('<I', b)
    return (frames, *packed(b[4:]))
