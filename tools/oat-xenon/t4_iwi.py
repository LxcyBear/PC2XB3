"""Decode T4 PC v6 IWI images to the logical block stream used by the Xenon encoder."""
from __future__ import annotations

from functools import lru_cache
import struct



def require(condition, detail):
    if not condition:
        raise ValueError(str(detail))

DXT1 = 0x1A200152
DXT3 = 0x1A200153
DXT5 = 0x1A200154
DXN = 0x1A200171
XRGB = 0x28280186
ARGB = 0x18280186
L8 = 0x28000102


@lru_cache(maxsize=65536)
def green_bc4(c0, c1, indices):
    """Map the BC3 green interpolation to BC4, including the constant-color case."""
    v0 = (c0 << 2) | (c0 >> 4)
    v1 = (c1 << 2) | (c1 >> 4)
    if v0 == v1:
        return bytes((v0, v1)) + bytes(6)
    high, low = max(v0, v1), min(v0, v1)
    # BC3 always uses four colors. Palette entries 4 and 5 are nearest
    # to the one-third and two-thirds interpolants in an eight-entry BC4 block.
    mapping = (0, 1, 3, 6) if v0 > v1 else (1, 0, 6, 3)
    packed = sum(mapping[(indices >> (2 * i)) & 3] << (3 * i) for i in range(16))
    return bytes((high, low)) + packed.to_bytes(6, "little")


def normal_blocks(buf):
    """T4 PC normals store X in alpha and Y in green. Xbox uses two BC4 blocks."""
    result = bytearray()
    for alpha, first, second, bits in struct.iter_unpack("<8sHHI", buf):
        result.extend(alpha)
        result.extend(green_bc4((first >> 5) & 63, (second >> 5) & 63, bits))
    return bytes(result)


def power_of_two(blob, kind, flags, w, h):
    """Resample a single-level uncompressed image, as authors use for posters, to the next power of two."""
    from PIL import Image
    import io
    if kind in (11, 12, 13):
        # A single compressed level, like a 720x720 DXT5 scope overlay. The result is stored uncompressed,
        # so round down rather than up: it would cost four times the memory for no visible gain.
        block = {11: 8, 12: 16, 13: 16}[kind]
        require(flags & 2 and not flags & 4 and w % 4 == 0 and h % 4 == 0 and len(blob) == 28 + (w//4)*(h//4)*block,
                "Unsupported IWI dimensions")
        fourcc = {11: b"DXT1", 12: b"DXT3", 13: b"DXT5"}[kind]
        dds = (b"DDS " + struct.pack("<7I", 124, 0x81007, h, w, (w//4)*(h//4)*block, 0, 1) + bytes(44) +
               struct.pack("<2I4s5I", 32, 4, fourcc, 0, 0, 0, 0, 0) + struct.pack("<5I", 0x1000, 0, 0, 0, 0) + blob[28:])
        size = tuple(1 << (n.bit_length() - 1) for n in (w, h))
        pixels = Image.open(io.BytesIO(dds)).convert("RGBA").resize(size, Image.Resampling.LANCZOS).tobytes()
        n = 28 + len(pixels)
        return struct.pack("<4sBB3H4I", blob[:4], 1, flags, *size, 1, n, n, n, n) + pixels
    mode, pitch = {1: ("RGBA", 4), 2: ("RGB", 3)}.get(kind, (None, 0))
    require(mode and flags & 2 and not flags & 4 and len(blob) == 28 + w*h*pitch, "Unsupported IWI dimensions")
    size = tuple(1 << (n-1).bit_length() for n in (w, h))
    pixels = Image.frombytes(mode, (w, h), blob[28:]).resize(size, Image.Resampling.LANCZOS).tobytes()
    n = 28 + len(pixels)
    return struct.pack("<4sBB3H4I", blob[:4], kind, flags, *size, 1, n, n, n, n) + pixels


def decode_iwi(blob, semantic):
    require(len(blob) >= 28 and blob[:3] == b"IWi" and blob[3] in (6, 13), "Expected T4 v6 IWI")
    if blob[3] == 13:
        # A later game's container around the same levels: 48 byte header, offsets at 16.
        require(len(blob) >= 48, "Truncated IWI header")
        bounds = [n - 20 for n in struct.unpack_from("<4I", blob, 16)]
        flags = blob[5]
        require(not flags & ~0x12, "Unsupported v13 IWI flags")
        blob = b"IWi\x06" + blob[4:12] + struct.pack("<4I", *bounds) + blob[48:]
    kind, flags, w, h, depth, *bounds = struct.unpack_from("<BB3H4I", blob, 4)
    require(0 < w <= 8192 and 0 < h <= 8192, "Unsupported IWI dimensions")
    if w & (w-1) or h & (h-1):
        require(depth == 1, "Unsupported IWI shape")
        blob = power_of_two(blob, kind, flags, w, h)
        kind, flags, w, h, depth, *bounds = struct.unpack_from("<BB3H4I", blob, 4)
    require(depth == 1 and not flags & 8 and (not flags & 4 or w == h), "Unsupported IWI shape")
    formats = {1: (ARGB, 1, 4), 2: (XRGB, 1, 3), 4: (L8, 1, 1), 11: (DXT1, 4, 8),
               12: (DXT3, 4, 16), 13: (DXN if semantic in (5, 14) else DXT5, 4, 16)}
    require(kind in formats, f"Unsupported IWI pixel format {kind}")
    fmt, edge, pitch = formats[kind]
    faces = 6 if flags & 4 else 1
    levels = 1 if flags & 2 else max(w, h).bit_length()
    if bounds[0] == len(blob) - 8:
        blob = blob[:bounds[0]]     # eight bytes appended after the largest level
    cursor = len(blob)
    # One author tool adds its offsets up from the smallest level instead of the largest, and for DXT3
    # leaves out the 1x1 level. Its levels are still stored smallest first (measured on all 91 known
    # files). Only that exact table is accepted, and the total size is checked below.
    sizes = [max(1, (w >> n) // edge) * max(1, (h >> n) // edge) * faces * pitch for n in range(levels)]
    if levels > 1 and bounds[0] == len(blob) == 28 + sum(sizes[:-1]):
        sizes.pop()
        levels -= 1
    stepped = levels > 3 and bounds == [cursor - sum(sizes[levels-n:]) for n in range(4)]
    logical = bytearray()
    for level in range(levels):
        width = max(1, (w >> level) // edge)
        height = max(1, (h >> level) // edge)
        count = width * height * faces * pitch
        require(cursor - count >= 28, f"Truncated IWI at mip {level}")
        if level < 4 and not stepped:
            require(bounds[level] == cursor, f"Inconsistent IWI offset for mip {level}")
        chunk = blob[cursor-count:cursor]
        cursor -= count
        if fmt == DXN:
            chunk = normal_blocks(chunk)
        elif fmt == XRGB:
            rgba = bytearray(len(chunk) // 3 * 4)
            rgba[0::4], rgba[1::4], rgba[2::4] = chunk[0::3], chunk[1::3], chunk[2::3]
            rgba[3::4] = bytes([255]) * (len(chunk) // 3)
            chunk = rgba
        logical.extend(chunk)
    # Some tools write one more 1x1 level than the size needs (seen on a Black Ops reflex sight). Skip exactly that.
    require(cursor == 28 or cursor - 28 == faces * pitch, "Extra IWI bytes")
    # An IWI includes all levels. The resulting native image is self-contained.
    return w, h, fmt, levels, flags & ~16, bytes(logical)
