"""Black Ops PC IWI (version 13) images to the linear levels the Xenos texture encoder takes.

The levels are stored as in World at War's version 6 files, so t4_iwi decodes them once the header flags are
reduced to the ones it knows: Black Ops adds no-picmip (1), streaming (0x10), 0x20 and the clamp bits (0x40, 0x80),
none of which change the pixel data.
"""
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / 'tools' / 'oat-xenon'))
from t4_iwi import decode_iwi, ARGB, XRGB, L8, DXT1, DXT3, DXT5, DXN  # noqa: E402
R5G6B5, G16R16 = 0x28280144, 0x2d200199

import struct

NO_MIPS, CUBE, VOLUME = 2, 4, 8
LUMINANCE_ALPHA = 3     # two bytes a pixel: widened to the four-byte RGBA layout (format 1) the encoder takes


def widen_luminance_alpha(blob):
    data = blob[48:]
    out = bytearray(len(data) * 2)
    out[0::4] = out[1::4] = out[2::4] = data[0::2]
    out[3::4] = data[1::2]
    head = bytearray(blob[:48]); head[4] = 1
    for i in range(8):
        o, = struct.unpack_from('<I', head, 16 + 4*i)
        if o >= 48: struct.pack_into('<I', head, 16 + 4*i, 48 + (o - 48) * 2)
    return bytes(head) + bytes(out)


def decode(blob, semantic):
    """(width, height, format, levels, cube, linear levels) of a version 13 IWI."""
    if len(blob) < 48 or blob[:3] != b'IWi' or blob[3] != 13:
        raise ValueError('not a Black Ops IWI')
    flags = blob[5]
    if flags & VOLUME:
        raise ValueError('volume textures are not supported')
    if blob[4] == LUMINANCE_ALPHA:
        blob = widen_luminance_alpha(blob)
    bounds = [n - 20 for n in struct.unpack_from('<4I', blob, 16)]
    v6 = b'IWi\x06' + bytes((blob[4], flags & (NO_MIPS | CUBE))) + blob[6:12] + struct.pack('<4I', *bounds) + blob[48:]
    w, h, fmt, levels, _, linear = decode_iwi(v6, semantic)
    return w, h, fmt, levels, bool(flags & CUBE), linear


# GfxImageLoadDef formats (D3DFORMAT) of images whose pixels the PC zone carries itself: lightmaps, reflection
# probes and generated images. -> (encoder format, block edge, bytes a block)
D3D = {0x31545844: (DXT1, 4, 8), 0x33545844: (DXT3, 4, 16), 0x35545844: (DXT5, 4, 16),
       21: (ARGB, 1, 4), 23: (R5G6B5, 1, 2), 34: (G16R16, 1, 4), 50: (L8, 1, 1)}


def from_load_def(levels, flags, d3dformat, data, w, h):
    """(format, levels, cube, linear levels) from a PC loadDef. D3D stores cube maps face by face, each face
    with all its levels; the encoder wants each level with all its faces."""
    if d3dformat not in D3D:
        raise ValueError(f'unsupported load-def format {d3dformat:#x}')
    fmt, edge, pitch = D3D[d3dformat]
    cube = bool(flags & CUBE)
    faces = 6 if cube else 1
    if flags & NO_MIPS: levels = 1
    if not levels: levels = max(w, h).bit_length()
    sizes = [max(1, (w >> n) // edge) * max(1, (h >> n) // edge) * pitch for n in range(levels)]
    if sum(sizes) * faces != len(data):
        raise ValueError(f'load-def size {len(data)} for {w}x{h} {levels} levels')
    if not cube: return fmt, levels, False, bytes(data)
    face = sum(sizes); out = bytearray()
    for n in range(levels):
        at = sum(sizes[:n])
        for f in range(6): out += data[f*face + at: f*face + at + sizes[n]]
    return fmt, levels, True, bytes(out)


def placeholder(name):
    """A 4x4 stand-in for an image whose pixels exist nowhere on this machine: flat normal or mid grey."""
    n = name.lower()
    px = bytes((255, 127, 127, 255)) if n.endswith('_n') or 'normal' in n else bytes((128, 128, 128, 255))
    return 4, 4, ARGB, 1, False, px * 16
