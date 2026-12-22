"""Compare converted PC assets with the same assets in an Xbox 360 zone.

python -m bo1.compare PC.ff PC.jsonl XBOX.zone XBOX.jsonl [kind ...]

The stock zones hold the same assets on both platforms (common_zombie, for instance), so every difference
between a converted PC record and the Xbox one points at a conversion rule still to write. Pointer fields are
masked: their values are file offsets, which differ legitimately.
"""
import sys
from collections import Counter, defaultdict
from .graph import Zone, Asset, KINDS
from .convert import Encoder
from .fields import flat, known, native_scripts


def field_at(typ, off):
    if not known('xb', typ): return '?'
    sz, al, leaves = flat('xb', typ)
    off %= sz
    for p, o, s, k in leaves:
        if o <= off < o+s: return p or typ
    return '?'


# Fields that are close rather than exact on purpose: (record, offset, size). The console's vertex normals were
# packed from source data the PC files no longer hold (bo1.models); memUsage counts the console's own allocations.
INEXACT = {'GfxPackedVertex': ((24, 8),), 'XModel': ((224, 4),)}


NEAR = False     # set by --near: tolerate recomputed floats


def masked(data, refs, typ=None, width=1):
    if data is None: return None
    d = bytearray(data)
    for o, n in INEXACT.get(typ, ()):
        for i in range(0, len(d), width): d[i+o:i+o+n] = bytes(n)
    for r in refs:
        if r.at is not None: d[r.at:r.at+4] = b'\xff\xff\xff\xff'
    return bytes(d)


def compare(enc, pa, xa):
    """None when every record matches, otherwise (record type, field, detail)."""
    seen = set()
    def walk(p, x):
        if id(p) in seen: return None
        seen.add(id(p))
        try:
            e = enc.encode(p)
        except Exception as ex:
            return (p.typ, 'error', str(ex)[:160])
        same = {'std::int16_t': 'short', 'int16_t': 'short', 'std::uint16_t': 'unsigned short', 'uint16_t': 'unsigned short',
                'std::uint8_t': 'unsigned char', 'uint8_t': 'unsigned char', 'std::int32_t': 'int', 'std::uint32_t': 'unsigned int', 'vec3_t': 'float[3]', 'raw_byte16': 'char'}
        if same.get(e.typ, e.typ).rstrip('*') != same.get(x.typ, x.typ).rstrip('*'):
            return (p.typ, 'type', f'{e.typ} vs {x.typ}')
        a, b = masked(e.data, e.refs, x.typ, x.width), masked(x.data, x.refs, x.typ, x.width)
        if (a is None) != (b is None) or e.size != x.size:
            return (p.typ, 'size', f'{e.size} vs {x.size} (count {p.count}, width {e.width} vs {x.width})')
        if a != b and x.typ == 'ScriptString' and enc.scripts and len(a) == len(b):
            sa = [enc.scripts[int.from_bytes(a[i:i+2], 'big')] for i in range(0, len(a), 2)]
            sb = [enc.scripts[int.from_bytes(b[i:i+2], 'big')] for i in range(0, len(b), 2)]
            if sa == sb: a = b              # the same strings, numbered differently in a table with duplicates
        if a != b and len(a) == len(b) and enc.scripts:
            w, at = native_scripts(x.typ)
            if at:      # script string fields: the same text can sit at two indices of a table with duplicates
                a, b = bytearray(a), bytearray(b)
                for i in range(0, len(a), w):
                    for o in at:
                        sa = enc.scripts[int.from_bytes(a[i+o:i+o+2], 'big')]
                        sb = enc.scripts[int.from_bytes(b[i+o:i+o+2], 'big')]
                        if sa == sb: a[i+o:i+o+2] = b[i+o:i+o+2]
                a, b = bytes(a), bytes(b)
        if a != b and len(a) == len(b) and len(a) % 4 == 0 and NEAR:
            # Floats the console linker recomputed: accept words a few units in the last place apart.
            a = bytearray(a)
            for i in range(0, len(a), 4):
                u, v = int.from_bytes(a[i:i+4], 'big'), int.from_bytes(b[i:i+4], 'big')
                if u != v and abs(u - v) <= 8 and u >> 31 == v >> 31 and (u >> 23) & 255 not in (0, 255): a[i:i+4] = b[i:i+4]
            a = bytes(a)
        if a != b:
            i = next(i for i in range(len(a)) if a[i] != b[i])
            return (p.typ, field_at(x.typ, i), f'offset {i % max(1, x.width)} of {x.width}: {a[i:i+8].hex()} vs {b[i:i+8].hex()}')
        er = [r for r in e.refs if not isinstance(r.target, Asset)]
        xr = [r for r in x.refs if not isinstance(r.target, Asset)]
        if len(er) != len(xr):
            return (p.typ, 'refs', f'{len(er)} vs {len(xr)}: {[r.target.typ for r in er]} vs {[r.target.typ for r in xr]}'[:200])
        for r1, r2 in zip(er, xr):
            if r1.at != r2.at:
                return (p.typ, 'ref position', f'{r1.at} vs {r2.at} ({r1.target.typ} / {r2.target.typ})')
            bad = walk(r1.target, r2.target)
            if bad: return bad
        return None
    return walk(pa.header, xa.header)


def main(pc_ff, pc_lay, xb_zone, xb_lay, *kinds):
    pc, xb = Zone(pc_ff, pc_lay), Zone(xb_zone, xb_lay)
    enc = Encoder(list(xb.scripts))
    ok = Counter(); bad = defaultdict(Counter); example = {}
    for a in pc.assets:
        kind = KINDS[a.kind]
        if kinds and kind not in kinds: continue
        x = xb.by_key.get(a.identity)
        if x is None: continue
        r = compare(enc, a, x)
        if r is None: ok[kind] += 1
        else:
            bad[kind][r[:2]] += 1
            example.setdefault((kind, r[:2]), (a.name, r[2]))
    for kind in sorted(set(ok) | set(bad), key=lambda k: -(ok[k] + sum(bad[k].values()))):
        n = sum(bad[kind].values())
        print(f'{kind:16} match {ok[kind]:5}   differ {n:5}')
        for (t, f), c in bad[kind].most_common(6):
            name, detail = example[(kind, (t, f))]
            print(f'     {c:5} x {t}.{f}   e.g. {name}: {detail}')


if __name__ == '__main__':
    args = sys.argv[1:]
    if '--near' in args: args.remove('--near'); NEAR = True
    main(*args)
