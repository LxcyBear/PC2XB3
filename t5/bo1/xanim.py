"""XAnimParts, PC to Xbox 360.

The header gains two bone-count slots: the console has three rotation encodings where the PC has two.
PC order: no quat, half, full, half (no size), full (no size), small trans, trans, trans (no size), no trans, all.
Xbox order: no quat, half, full, precision, half (no size), full (no size), precision (no size), then as the PC.

Rotation data is repacked: half quats (two int16) become one 16-bit packed word, full quats (four int16) become
48-bit precision quats (three int16), the encoding the stock console animations use when they keep full detail.
Bone order is unchanged, so translation tracks, which name bones by index, copy across as they are.
"""
import struct
from .graph import require
from .quats import pack48, pack16

H = struct.Struct('<I6H4BI10s3B')          # PC header up to isDefault (37 bytes)
TAIL = struct.Struct('<II4f')               # randomDataShortCount .. loopEntryTime, at 40
PTRS = range(64, 104, 4)
NAMES, DBYTE, DSHORT, DINT, RSHORT, RBYTE, RINT, INDICES = 64, 68, 72, 76, 80, 84, 88, 92


class Cursor:
    def __init__(self, data, fmt, size):
        self.data, self.fmt, self.size, self.pos = bytes(data or b''), fmt, size, 0

    def take(self, n):
        require(self.pos + n*self.size <= len(self.data), ('xanim data exhausted', self.fmt, n))
        v = struct.unpack_from(f'<{n}{self.fmt}', self.data, self.pos); self.pos += n*self.size
        return list(v)

    def rest(self):
        n = (len(self.data) - self.pos) // self.size
        return self.take(n)


def convert(header, children, sid):
    """header: PC XAnimParts bytes. children: {pointer offset: bytes}. sid: PC script id -> output id.
    Returns the Xbox header and {pointer offset: Xbox bytes} for every child that changes."""
    (name, nbyte, nshort, nint, nrbyte, nrint, frames, loop, delta, lhik, stream, fsize, counts, notify, atype, default) = H.unpack_from(header)
    rshort_n, index_n, rate, freq, primed, entry = TAIL.unpack_from(header, 40)
    counts = list(counts)
    no_quat, half, full, half_ns, full_ns = counts[:5]
    byte_idx = frames < 256

    db = Cursor(children.get(DBYTE), 'B', 1); ds = Cursor(children.get(DSHORT), 'h', 2)
    rs = Cursor(children.get(RSHORT), 'h', 2); ix = Cursor(children.get(INDICES), 'H', 2)
    out_db, out_ds, out_rs, out_ix = [], [], [], []

    def indices():
        size = ds.take(1)[0] & 0xffff; out_ds.append(size); n = size + 1
        if byte_idx: out_db.extend(db.take(n))
        elif size >= 64:
            out_ix.extend(ix.take(n)); out_ds.extend(ds.take((n - 2)//256 + 2))
        else: out_ds.extend(ds.take(n))
        return n

    for _ in range(half):
        n = indices()
        for _ in range(n): out_rs.append(pack16(rs.take(2)))
    for _ in range(full):
        n = indices()
        for _ in range(n): out_rs.extend(pack48(rs.take(4)))
    for _ in range(half_ns): out_ds.append(pack16(ds.take(2)))
    for _ in range(full_ns): out_ds.extend(pack48(ds.take(4)))
    # Translation tracks follow in every stream, unchanged.
    out_db += db.rest(); out_ds += ds.rest(); out_rs += rs.rest(); out_ix += ix.rest()
    require(len(out_db) == nbyte, ('xanim dataByte count', len(out_db), nbyte))
    require(len(out_ix) == index_n or not byte_idx and index_n == 0 and not out_ix, ('xanim index count', len(out_ix), index_n))

    xcounts = [no_quat, half, 0, full, half_ns, 0, full_ns] + counts[5:]
    x = bytearray(104)
    struct.pack_into('>I6H4BI', x, 0, name, nbyte, len(out_ds), nint, nrbyte, nrint, frames, loop, delta, lhik, stream, fsize)
    x[24:36] = bytes(xcounts)
    x[36:40] = bytes((notify, atype, default, 0))
    struct.pack_into('>II4f', x, 40, len(out_rs), index_n, rate, freq, primed, entry)
    for o in PTRS: x[o:o+4] = header[o:o+4][::-1]

    new = {}
    def halves(v, signed=True): return struct.pack(f'>{len(v)}{"h" if signed else "H"}', *[(a & 0xffff) - (0x10000 if signed and a & 0x8000 else 0) for a in v])
    if DSHORT in children: new[DSHORT] = halves(out_ds)
    if RSHORT in children: new[RSHORT] = halves(out_rs)
    if INDICES in children: new[INDICES] = halves(out_ix, False)
    if DINT in children: new[DINT] = bytes(b for i in range(0, len(children[DINT]), 4) for b in children[DINT][i:i+4][::-1])
    if NAMES in children:
        v = children[NAMES]
        new[NAMES] = b''.join(struct.pack('>H', sid(struct.unpack_from('<H', v, i)[0])) for i in range(0, len(v), 2))
    return bytes(x), new
