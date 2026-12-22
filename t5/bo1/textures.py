"""Black Ops PC images to Xbox 360 GfxImage records with their pixels in the zone.

Pixels come from the IWI files the PC game streams: the map's own archives and loose images first, then the
game's. PC2XB3's Xenos encoder (tools/source-driven/TextureEncode) tiles the levels and writes the 52-byte texture
header; on the stock common_zombie images both match the console's own, apart from zero padding the console omits.
"""
import struct
import subprocess
import zipfile
from dataclasses import replace
from pathlib import Path
from .graph import Ref, Span, require
from .iwi import decode, from_load_def, placeholder

ROOT = Path(__file__).resolve().parents[2]
ENCODER = ROOT / 'tools/source-driven/TextureEncode/bin/Release/net8.0/TextureEncode.exe'
PIXEL_BLOCK, PIXEL_ALIGN = 2, 4096     # XFILE_BLOCK_DELAY (read after the zone's other data), page aligned, as stock


class TextureSource:
    def __init__(self, archives=(), loose=(), game=None):
        """archives: .iwd files, loose: folders holding images/*.iwi, game: the PC game's main folder.
        Earlier entries win."""
        self.index = {}
        for folder in loose:
            for p in sorted(Path(folder).glob('images/*.iwi')):
                self.index.setdefault(p.stem.lower(), (p, None))
        names = [*archives, *(sorted(Path(game).glob('*.iwd'), key=lambda p: (p.name.startswith('localized'), p.name), reverse=True) if game else [])]
        for a in names:
            with zipfile.ZipFile(a) as z:
                for n in z.namelist():
                    if n.lower().startswith('images/') and n.lower().endswith('.iwi'):
                        self.index.setdefault(Path(n).stem.lower(), (Path(a), n))
        self.proc = None
        self.missing = []

    def read(self, name):
        src = self.index.get(name.lower())
        if src is None: return None
        path, member = src
        if member is None: return path.read_bytes()
        with zipfile.ZipFile(path) as z: return z.read(member)

    def encode_levels(self, linear, w, h, fmt, levels, cube):
        if self.proc is None:
            self.proc = subprocess.Popen([str(ENCODER)], stdin=subprocess.PIPE, stdout=subprocess.PIPE)
        self.proc.stdin.write(struct.pack('<5I?', len(linear), w, h, fmt, levels, cube) + linear)
        self.proc.stdin.flush()
        base, nt, np_ = struct.unpack('<III', self.proc.stdout.read(12))
        body = self.proc.stdout.read(nt + np_)
        require(nt == 52 and len(body) == nt + np_, 'texture encoder')
        return base, body[:nt], body[nt:]

    def close(self):
        if self.proc:
            self.proc.stdin.write(bytes(4)); self.proc.stdin.close(); self.proc.wait(); self.proc = None

    def image(self, s):
        """The Xbox GfxImage for the PC record s. Images with no pixels anywhere get a placeholder (self.missing)."""
        b = bytes(s.data)
        require(len(b) == 52, ('GfxImage', len(b)))
        name = s.string(44).decode('latin1')
        load = next((r.target for r in s.refs if r.at == 0), None)
        inline = load is not None and load.data is not None and struct.unpack_from('<I', load.data, 8)[0]
        if inline:
            levels, flags, d3d, size = struct.unpack_from('<BB2xII', load.data)
            data = next(bytes(r.target.data) for r in load.refs)
            w, h = struct.unpack_from('<HH', b, 20)
            fmt, levels, cube, linear = from_load_def(levels, flags, d3d, data[:size], w, h)
        else:
            blob = self.read(name)
            try:
                if blob is None: raise LookupError('no file')
                w, h, fmt, levels, cube, linear = decode(blob, b[5])
            except (LookupError, ValueError, AssertionError) as e:
                self.missing.append((name, str(e)))
                w, h, fmt, levels, cube, linear = placeholder(name)
        base, texture, pixels = self.encode_levels(linear, w, h, fmt, levels, cube)
        x = bytearray(156)
        x[0:52] = texture
        x[52:55] = b[4:7]                                   # mapType, semantic, category
        x[55] = 1       # delayLoadPixels: the pixels are in the zone's delay block, as in every stock in-zone image
        struct.pack_into('>I3HBB', x, 56, len(pixels), w, h, 1, levels, 0)
        struct.pack_into('<I', x, 68, base)                 # stored little-endian, as World at War's
        struct.pack_into('>I', x, 76, fmt)
        x[148:152] = b[44:48][::-1]
        x[152:156] = b[48:52][::-1]                         # hash
        px = Span('unsigned char', PIXEL_BLOCK, PIXEL_ALIGN, len(pixels), 1, len(pixels), pixels)
        refs = [*[replace(r, at=148) for r in s.refs if r.at == 44], Ref(72, px)]     # loader order: name, then pixels
        return replace(s, data=bytes(x), size=156, width=156, refs=refs)
