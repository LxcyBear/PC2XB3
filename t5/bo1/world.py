"""Black Ops PC GfxWorld data to Xbox 360, worked out against the stock zombie_theater on both platforms.

The console linker reorders world vertices and indices, so most of these were checked by meaning (vertices
matched by position, placements by origin) rather than byte for byte.
"""
import struct
from .models import unit10

# World vertex: xyz, binormalSign, colour (bytes reversed, i.e. word-swapped), two texture and two lightmap
# coordinates swap as words; normal and tangent are repacked to 10:10:10.
def vertices(data):
    assert len(data) % 44 == 0, len(data)
    out = bytearray(len(data))
    for i in range(0, len(data), 44):
        w = struct.unpack_from('<9I2I', data, i)
        struct.pack_into('>9I2I', out, i, *w[:9], unit10(w[9]), unit10(w[10]))
    return bytes(out)


def unit10_float(v):
    out = 0
    for k in range(3):
        out |= (round(max(-1.0, min(1.0, v[k])) * 511) & 1023) << (10*k)
    return out


def model_placements(data):
    """GfxStaticModelDrawInst, PC 76 bytes to 44: the 3x3 axis becomes three 10:10:10 vectors; the cache
    indices (filled at run time) go."""
    assert len(data) % 76 == 0, len(data)
    out = bytearray(len(data) // 76 * 44)
    for i in range(len(data) // 76):
        p, q = 76*i, 44*i
        cull, ox, oy, oz = struct.unpack_from('<4f', data, p)
        axis = struct.unpack_from('<9f', data, p + 16)
        scale, model, flags = struct.unpack_from('<fII', data, p + 52)
        light, probe, primary = struct.unpack_from('<HBB', data, p + 72)
        struct.pack_into('>4f3IfIIHBB', out, q, cull, ox, oy, oz,
                         *(unit10_float(axis[3*k:3*k+3]) for k in range(3)), scale, model, flags, light, probe, primary)
    return bytes(out)


def light_grid_rows(raw, starts):
    """Rows of the light grid: four halves and a word, then a byte table. starts are in 4-byte units."""
    out = bytearray(raw)
    for s in sorted(set(starts)):
        o = 4*s
        if o + 12 > len(raw): continue      # rows with no data
        out[o:o+8] = struct.pack('>4H', *struct.unpack_from('<4H', raw, o))
        out[o+8:o+12] = raw[o+8:o+12][::-1]
    return bytes(out)


def vis_bits(count):
    """Run-time visibility: the PC keeps a byte per surface or model, the console a bit, in 128-bit words."""
    return (count + 127) // 128 * 16
