"""Black Ops PC model data to Xbox 360.

Vertex normals and tangents are PackedUnitVec on the PC: three bytes centred on 127 and a scale byte, decoded
as (c - 127) * (scale + 192) / 32385. The console stores them as signed 10:10:10 (DEC3N, x in the low bits)
of the unit vector. The stock console vertices were packed from the source data, so these come out within half
a degree of them rather than bit-exact.
"""
import math
import struct


def unit10(v):
    s = ((v >> 24) + 192) / 32385
    c = [((v >> (8*i) & 255) - 127) * s for i in range(3)]
    n = math.sqrt(c[0]*c[0] + c[1]*c[1] + c[2]*c[2]) or 1.0
    out = 0
    for i in range(3):
        out |= (round(max(-1.0, min(1.0, c[i] / n)) * 511) & 1023) << (10*i)
    return out


def vertices(data):
    """GfxPackedVertex[]: xyz, binormalSign, texCoord (a half pair kept as one word) swap as words; colour reversed as
    a word (PC BGRA bytes, console ARGB); normal and tangent repacked."""
    require_len = len(data) % 32 == 0
    assert require_len, len(data)
    out = bytearray(len(data))
    for i in range(0, len(data), 32):
        x, y, z, sign, colour, tc, nrm, tan = struct.unpack_from('<4f4sIII', data, i)
        struct.pack_into('>4f4sIII', out, i, x, y, z, sign, colour[::-1], tc, unit10(nrm), unit10(tan))
    return bytes(out)
