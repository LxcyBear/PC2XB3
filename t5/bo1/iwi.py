"""Black Ops PC IWI (version 13) images to the linear levels the Xenos texture encoder takes.

The levels are stored as in World at War's version 6 files, so t4_iwi decodes them once the header flags are
reduced to the ones it knows: Black Ops adds no-picmip (1), streaming (0x10), 0x20 and the clamp bits (0x40, 0x80),
none of which change the pixel data.
"""
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / 'tools' / 'oat-xenon'))
from t4_iwi import decode_iwi, ARGB, XRGB, L8, DXT1, DXT3, DXT5, DXN  # noqa: E402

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
    b = bytearray(blob); b[5] = flags & (NO_MIPS | CUBE)
    if flags & CUBE:
        raise ValueError('cube maps are not supported yet')
    w, h, fmt, levels, _, linear = decode_iwi(bytes(b), semantic)
    return w, h, fmt, levels, bool(flags & CUBE), linear
