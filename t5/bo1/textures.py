"""Black Ops PC images to Xbox 360 GfxImage records, with their pixels in the zone or in the map's own image pack.

Pixels come from the IWI files the PC game streams: the map's own archives and loose images first, then the
game's. PC2XB3's Xenos encoder (tools/source-driven/TextureEncode) tiles the levels and writes the 52-byte texture
header. On the stock common_zombie images both match the console's own.
"""
import hashlib
import io
import struct
import os
import shutil
import subprocess
import zipfile
import zlib
from dataclasses import replace
from pathlib import Path
from .graph import KINDS, Ref, Span, Zone, require
from .iwi import decode, from_load_def, placeholder, ARGB, XRGB, L8, DXT1, DXT3, DXT5, DXN, R5G6B5, G16R16

# (block edge, bytes a block) of the linear levels the encoder takes
BLOCKS = {DXT1: (4, 8), DXT3: (4, 16), DXT5: (4, 16), DXN: (4, 16), ARGB: (1, 4), XRGB: (1, 4), L8: (1, 1),
          R5G6B5: (1, 2), G16R16: (1, 4)}


def shrink(w, h, fmt, levels, cube, linear, max_size):
    """Drop the largest mip levels until neither side exceeds max_size (images without mips stay)."""
    edge, pitch = BLOCKS[fmt]
    faces = 6 if cube else 1
    cut = 0
    while max(w, h) > max_size and levels > 1:
        cut += max(1, w // edge) * max(1, h // edge) * faces * pitch
        w, h, levels = max(1, w >> 1), max(1, h >> 1), levels - 1
    linear = linear[cut:]
    if levels == 1 and not cube and fmt in (ARGB, XRGB):
        # No smaller level to keep: halve with a 2x2 box filter (four bytes a pixel).
        while max(w, h) > max_size and w > 1 and h > 1:
            src, out = linear, bytearray((w // 2) * (h // 2) * 4)
            row = w * 4
            for y in range(h // 2):
                a, b = 2 * y * row, (2 * y + 1) * row
                for x in range(w // 2):
                    o = (y * (w // 2) + x) * 4
                    for c in range(4):
                        out[o + c] = (src[a + 8*x + c] + src[a + 8*x + 4 + c] + src[b + 8*x + c] + src[b + 8*x + 4 + c] + 2) >> 2
            linear, w, h = bytes(out), w // 2, h // 2
    return w, h, fmt, levels, cube, linear

# Formats that add_levels takes, and Pillow's names of the compressed ones: (in a file, when saving)
COMPRESSED = {DXT1: (b'DXT1', 'DXT1'), DXT3: (b'DXT3', 'DXT3'), DXT5: (b'DXT5', 'DXT5'), DXN: (b'ATI2', 'BC5')}
CAN_ADD_LEVELS = {ARGB, XRGB, *COMPRESSED}


def add_levels(w, h, fmt, linear):
    """Mip levels for an image that has only one, so that it can be streamed or made smaller."""
    from PIL import Image
    if fmt in COMPRESSED:
        code, name = COMPRESSED[fmt]
        head = struct.pack('<4s7I44x2I4s20x5I', b'DDS ', 124, 0x81007, h, w, len(linear), 0, 1, 32, 4, code, 0x1000, 0, 0, 0, 0)
        im = Image.open(io.BytesIO(head + linear)); im.load()

        def data(im):
            x, y = (-(-n // 4) * 4 for n in im.size)        # whole blocks
            f = io.BytesIO(); (im if im.size == (x, y) else im.resize((x, y), Image.Resampling.NEAREST)).save(f, 'DDS', pixel_format=name)
            return f.getvalue()[148 if name == 'BC5' else 128:]     # after the header
    else:
        # Each byte is averaged by itself, so the order of the channels does not matter.
        im, data = Image.frombytes('RGBA', (w, h), linear), Image.Image.tobytes
    out, levels = [linear], 1
    while max(w, h) > 1:
        w, h = max(1, w >> 1), max(1, h >> 1)
        im = im.resize((w, h), Image.Resampling.BOX); out.append(data(im)); levels += 1
    return levels, b''.join(out)


ROOT = Path(__file__).resolve().parents[2]
EXE = 'TextureEncode' + ('.exe' if os.name == 'nt' else '')
# Ready made in a release, built by setup in a copy that runs from source.
ENCODER = next((p for p in (ROOT / 'bin' / EXE,) if p.is_file()),
               ROOT / 'tools/source-driven/TextureEncode/bin/Release/net8.0' / EXE)
PIXEL_BLOCK, PIXEL_ALIGN = 2, 4096     # XFILE_BLOCK_DELAY (read after the zone's other data), page aligned, as stock


PAGE, SECTOR = 4096, 2048
MAP_PACK = 3                           # the number of a pack that a zone brings
MAX_PARTS, MAX_STREAMED = 5, 1024      # sizes a streamed image can have, and the largest side any stock image with mips has


def level_pages(w, h, fmt):
    """Pages of one tiled mip level."""
    side, size = BLOCKS[fmt]
    x, y = ((-(-n // side) + 31) & ~31 for n in (w, h))
    return -(-x * y * size // PAGE)


def split(w, h, levels, fmt):
    """Pages of each mip level that is a streamed part of its own, largest first. The rest is one more part.
    Gives the parts of all 1914 streamed images of zombie_theater and zombie_moon. Empty: not worth streaming."""
    out = []
    while len(out) < min(levels, MAX_PARTS) - 1:
        n = len(out); w2, h2 = max(1, w >> n+1), max(1, h >> n+1); p = level_pages(max(1, w >> n), max(1, h >> n), fmt)
        if min(w2, h2) < 32 or p < 4 or level_pages(w2, h2, fmt) < 2: break
        out.append(p)
    return out


class ImagePack:
    """The pack a map's streamed images are read from: a header, the sector each entry starts at, the sectors each
    has (the top bit means compressed), then the entries. The smallest sizes come first, as in the stock packs."""
    def __init__(self, path):
        self.path = Path(path); self.temp = self.path.with_name(self.path.name + '.part'); self.file = None
        self.entries, self.first, self.known = [], [], {}       # (in first, offset, size, compressed)
        self.at = 0

    def add(self, pixels, parts):
        """Store an image, given largest part first. Returns the entry number of its largest part."""
        name = hashlib.sha256(pixels).digest()
        if name in self.known: return self.known[name]
        if self.file is None: self.file = self.temp.open('wb')
        number = self.known[name] = len(self.entries); at = 0
        for n in parts:
            self.file.write(pixels[at:at+n*PAGE]); self.entries.append((False, self.at, n*PAGE, False)); self.at += n*PAGE; at += n*PAGE
        self.first.append(pixels[at:]); self.entries.append((True, len(self.first) - 1, len(pixels) - at, False))
        return number

    def copy(self, parts):
        """Store the parts of another pack's image, (bytes, compressed) and largest first, as they are."""
        name = hashlib.sha256(b''.join(b for b, _ in parts)).digest()
        if name in self.known: return self.known[name]
        if self.file is None: self.file = self.temp.open('wb')
        number = self.known[name] = len(self.entries)
        for b, compressed in parts[:-1]:
            self.file.write(b); self.entries.append((False, self.at, len(b), compressed)); self.at += len(b)
        self.first.append(parts[-1][0]); self.entries.append((True, len(self.first) - 1, len(parts[-1][0]), parts[-1][1]))
        return number

    def close(self, keep=True):
        """Write the pack, if there is anything in it."""
        self.path.unlink(missing_ok=True)
        if self.file is None: return
        self.file.close()
        if keep:
            start = (28 + 6 * len(self.entries) + SECTOR - 1) // SECTOR
            small, at = [], start
            for b in self.first: small.append(at); at += len(b) // SECTOR
            sectors = [small[o] if first else at + o // SECTOR for first, o, n, _ in self.entries]
            counts = [n // SECTOR | compressed << 15 for first, o, n, compressed in self.entries]
            stamp = zlib.crc32(b''.join(self.known))
            # The third word is 2 to 41 in the stock image packs, and nothing is known to read it.
            head = struct.pack(f'>7I{len(sectors)}I{len(counts)}H', 0x70616b32, stamp, 2, len(sectors), SECTOR, start*SECTOR, 1, *sectors, *counts)
            with self.path.open('wb') as f, self.temp.open('rb') as big:
                f.write(head.ljust(start*SECTOR, b'\0'))
                for b in self.first: f.write(b)
                shutil.copyfileobj(big, f, 1 << 22)
        self.temp.unlink()


class PackedImages:
    """The images of a downloadable map: its console zone (zone, layout), and the pack that its streamed images are in.
    They are copied as they are, so the compressed ones stay compressed. Nothing is read before the first request."""
    def __init__(self, zone, layout, pack):
        self.source, self.path, self.images = (zone, layout), Path(pack), None

    def find(self, name):
        if self.images is None:
            image = KINDS.index('image')
            self.images = {a.name.lower(): a.header for a in Zone(*self.source).assets if a.kind == image and not a.external}
            with self.path.open('rb') as f:
                n = struct.unpack('>7I', f.read(28))[3]
                self.starts, self.counts = struct.unpack(f'>{n}I', f.read(4*n)), struct.unpack(f'>{n}H', f.read(2*n))
        return self.images.get(name.lower())

    def part(self, number):
        with self.path.open('rb') as f:
            f.seek(self.starts[number] * SECTOR); b = f.read((self.counts[number] & 0x7fff) * SECTOR)
        require(len(b) == (self.counts[number] & 0x7fff) * SECTOR, 'the image pack is cut short')
        return b, self.counts[number] >> 15


class TextureSource:
    def __init__(self, archives=(), loose=(), game=None, max_size=None):
        """archives: .iwd files, loose: folders holding images/*.iwi, game: the PC game's main folder.
        Earlier entries win."""
        self.index = {}
        self.max_streamed = MAX_STREAMED     # largest side of a streamed image
        self.max_size = max_size     # largest side kept, by dropping mip levels: in-zone pixels must fit in memory
        self.shrunk = 0
        self.sizes = []              # (pixel bytes, name, w, h, format, levels) of each image encoded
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
        self.pack = None             # an ImagePack for images that are streamed
        self.extra, self.copied = [], []        # PackedImages for images the PC files lack, and the names taken from them
        self.streamed = set()        # names of the images that may be
        self.resident = {}           # record of an image kept in memory -> (its pixel bytes, largest side, can be made smaller)
        self.used = {}               # (w, h, format, levels, cube) -> bytes the console needs of such an image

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

    def trim(self, pixels, w, h, fmt, levels, cube):
        """The pixels without the unused end of the area that holds the smallest mip levels, as in the stock files."""
        key = w, h, fmt, levels, cube
        n = self.used.get(key)
        if n is None:
            n = len(pixels)
            if levels > 1:
                side, size = BLOCKS[fmt]
                size *= sum(max(1, (w >> i) // side) * max(1, (h >> i) // side) for i in range(levels)) * (6 if cube else 1)
                full = self.encode_levels(b'\xff' * size, w, h, fmt, levels, cube)[2]
                n = -(-len(full.rstrip(b'\0')) // PAGE) * PAGE
            self.used[key] = n
        require(not any(pixels[n:]), ('pixels past the end', key))
        return pixels[:n]

    def close(self):
        if self.proc:
            self.proc.stdin.write(bytes(4)); self.proc.stdin.close(); self.proc.wait(); self.proc = None

    def copy(self, s, extra, found):
        """The console's own record of an image, under the name of the PC record s, with its pixels."""
        x = bytearray(found.data); names = [replace(r, at=148) for r in s.refs if r.at == 44]
        pixels = next((r.target for r in found.refs if r.at == 72 and r.target.data is not None), None)
        if pixels is not None:
            data = bytes(pixels.data); self.resident[s] = len(data), max(struct.unpack_from('>2H', x, 60)), False
            return replace(s, data=bytes(x), size=156, width=156, refs=[*names, Ref(72, Span('unsigned char', PIXEL_BLOCK, PIXEL_ALIGN, len(data), 1, len(data), data))])
        entries = [struct.unpack_from('>I', x, 92 + 12*i)[0] for i in range(x[144])]          # smallest first
        if not entries or self.pack is None: return None
        if entries[0] >> 24 == MAP_PACK:       # else it is in a pack that is always open
            first = self.pack.copy([extra.part(e & 0xffffff) for e in reversed(entries)])
            for i in range(len(entries)): struct.pack_into('>I', x, 92 + 12*i, MAP_PACK << 24 | first + len(entries) - 1 - i)
        return replace(s, data=bytes(x), size=156, width=156, refs=names)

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
                for extra in self.extra:
                    if (found := extra.find(name)) and (out := self.copy(s, extra, found)):
                        self.copied.append(name); return out
                self.missing.append((name, str(e)))
                w, h, fmt, levels, cube, linear = placeholder(name)
        stream = self.pack is not None and name.lower() in self.streamed and not cube
        too_large = self.max_size and max(w, h) > self.max_size and fmt in CAN_ADD_LEVELS and not cube
        if (stream or too_large) and levels == 1 and fmt in CAN_ADD_LEVELS and min(w, h) >= 64 and not (w & w-1 or h & h-1):
            levels, linear = add_levels(w, h, fmt, linear)
        most = self.max_streamed if stream else MAX_STREAMED
        limit = min(self.max_size or most, most) if levels > 1 else self.max_size
        if limit and max(w, h) > limit:
            w, h, fmt, levels, cube, linear = shrink(w, h, fmt, levels, cube, linear, limit)
            self.shrunk += 1
        base, texture, pixels = self.encode_levels(linear, w, h, fmt, levels, cube)
        pixels = self.trim(pixels, w, h, fmt, levels, cube)
        parts = split(w, h, levels, fmt) if stream else []
        self.sizes.append((len(pixels), name, w, h, fmt, levels))
        x = bytearray(156)
        x[0:52] = texture
        x[52:55] = b[4:7]                                   # mapType, semantic, category
        x[55] = 1       # delayLoadPixels: the pixels are in the zone's delay block, as in every stock in-zone image
        struct.pack_into('>I3HBB', x, 56, len(pixels), w, h, 1, levels, 0)
        struct.pack_into('<I', x, 68, base)                 # stored little-endian, as World at War's
        struct.pack_into('>I', x, 76, fmt)
        x[148:152] = b[44:48][::-1]
        x[152:156] = b[48:52][::-1]                         # hash
        names = [replace(r, at=148) for r in s.refs if r.at == 44]
        if parts:
            # The record has no size or pixels of its own, but up to five sizes in a pack, smallest first. Each
            # tells the pages up to and with it, its mip levels, width, height and pack entry.
            struct.pack_into('>I3HBB', x, 56, 0, 1, 1, 1, 1, 1)
            struct.pack_into('<I', x, 80, len(pixels))
            first, pages = self.pack.add(pixels, parts), len(pixels) // PAGE
            rows = []
            for i in range(len(parts) + 1):
                rows.append((pages, levels - i, max(1, w >> i), max(1, h >> i), MAP_PACK << 24 | first + i))
                pages -= parts[i] if i < len(parts) else 0
            for i, row in enumerate(reversed(rows)): struct.pack_into('>4HI', x, 84 + 12*i, *row)
            x[144] = len(rows); x[145] = b[11] & 63         # track: only groups images
            return replace(s, data=bytes(x), size=156, width=156, refs=names)
        self.resident[s] = len(pixels), max(w, h), levels > 1 or fmt in CAN_ADD_LEVELS and not cube and min(w, h) >= 64 and not (w & w-1 or h & h-1)
        px = Span('unsigned char', PIXEL_BLOCK, PIXEL_ALIGN, len(pixels), 1, len(pixels), pixels)
        refs = [*names, Ref(72, px)]     # loader order: name, then pixels
        return replace(s, data=bytes(x), size=156, width=156, refs=refs)
