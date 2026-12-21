"""Material technique slots: the console has 71 where the PC has 130 (no NVIDIA INTZ, instanced or
DLIGHT/GLIGHT combinations beyond one set). XBOX_TO_PC[x] is the PC slot whose state a console slot uses."""
XBOX_TO_PC = ([0, 1, 2, 3, 4, 5, 6, 9] + list(range(10, 24)) + list(range(38, 73)) + list(range(115, 121))
              + [121, 122, 123, 124, 125, 126, 127, 129])
assert len(XBOX_TO_PC) == 71

import struct
from .graph import require

# Console tables whose PC layout swaps by word groups: 'w' word, 'b' four bytes in order.
TABLES = {'MaterialTextureDef': 'wbbw', 'MaterialConstantDef': 'wbbbwwww', 'GfxStateBits': 'ww'}
NO_SLOT = (1, 3)        # float-z and shadow-map colour: the console technique sets have neither


def header(b, absent=()):
    """PC Material (192 bytes) to the console's 128. absent: console slots the technique set lacks.
    Returns the header and the PC state-table rows it uses, in their new order."""
    require(len(b) == 192, ('material header', len(b)))
    entries = [b[40 + p] for p in XBOX_TO_PC]
    placeholder = b[172] == 0     # a material from another zone: no states, entries left as they are
    if not placeholder:
        for j in (*NO_SLOT, *absent): entries[j] = 255
    order = []
    for e in entries:
        if e != 255 and e not in order and not placeholder: order.append(e)
    require(max(order, default=-1) < b[172] or placeholder, ('state entry out of range', order, b[172]))
    x = bytearray(128)
    x[0:4] = b[0:4][::-1]; x[4:8] = b[4:8][::-1]; x[8:12] = b[8:12]
    x[16:24] = b[16:24][::-1]; x[24:28] = b[24:28][::-1]; x[28:32] = b[28:32][::-1]
    x[32:103] = bytes(entries) if placeholder else bytes(255 if e == 255 else order.index(e) for e in entries)
    x[103], x[104], x[105], x[106], x[107] = b[170], b[171], len(order), b[173], b[174]
    for p, o in ((176, 112), (180, 116), (184, 120), (188, 124)): x[o:o+4] = b[p:p+4][::-1]
    if not order: x[124:128] = bytes(4)
    return bytes(x), order
