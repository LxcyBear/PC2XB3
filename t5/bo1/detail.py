"""Simpler far away versions (levels of detail) for models that a PC author made without them.

The console draws every placed copy of such a model in full at any distance. Stock models have two to four versions."""
import heapq
import math
import struct
from dataclasses import replace

from .graph import Asset, Ref, Span

MIN_TRIANGLES = 600                    # of a model that is worth it
MIN_TOTAL = 40000                      # triangles of all its placed copies together
SHARES = (.4, .12)                     # triangles kept in each version
NEAR = 8, 24                           # the distance of each version from the camera, in sizes of the model
LEAST = 400, 1000                      # and at least this
VERTEX = struct.Struct('<3ff4B2e2I')   # GfxPackedVertex: position, binormal sign, color, texture position, normal, tangent


def simplify(vertices, triangles, target):
    """Triangles (of the same vertices) after closing edges, least visible first, until target are left.
    A corner that moves takes the vertex there that is most like its own, so texture seams stay together."""
    places, at, twins = {}, [], []                 # vertices that differ only in texture or normal share a place
    for i, v in enumerate(vertices):
        p = places.setdefault(v[:3], len(places)); at.append(p)
        if p == len(twins): twins.append([])
        twins[p].append(i)
    points = list(places)
    faces = {n: t for n, t in enumerate(triangles) if len({at[i] for i in t}) == 3}
    around = [set() for _ in points]; edges = {}
    for n, t in faces.items():
        for i in t: around[at[i]].add(n)
        for a, b in ((0, 1), (1, 2), (2, 0)): edges.setdefault(frozenset((at[t[a]], at[t[b]])), []).append(n)

    def plane(t):
        a, b, c = (points[at[i]] for i in t)
        u, v = [b[k]-a[k] for k in range(3)], [c[k]-a[k] for k in range(3)]
        n = u[1]*v[2]-u[2]*v[1], u[2]*v[0]-u[0]*v[2], u[0]*v[1]-u[1]*v[0]
        return n, math.sqrt(sum(x*x for x in n)), a
    error = [[0.0]*10 for _ in points]

    def add(p, n, d, weight):
        q = (*n, d); e = error[p]; k = 0
        for i in range(4):
            for j in range(i, 4): e[k] += weight*q[i]*q[j]; k += 1
    for t in faces.values():
        n, size, a = plane(t)
        if size < 1e-9: continue
        n = [x/size for x in n]; d = -sum(x*y for x, y in zip(n, a))
        for i in t: add(at[i], n, d, size)
    for e, f in edges.items():
        if len(f) != 1: continue                   # an open edge: a plane that stands on it keeps the outline
        n, size, _ = plane(faces[f[0]]); a, b = (points[p] for p in e)
        if size < 1e-9: continue
        w = [b[k]-a[k] for k in range(3)]
        m = w[1]*n[2]-w[2]*n[1], w[2]*n[0]-w[0]*n[2], w[0]*n[1]-w[1]*n[0]; s = math.sqrt(sum(x*x for x in m))
        if s < 1e-9: continue
        m = [x/s for x in m]; d = -sum(x*y for x, y in zip(m, a))
        for p in e: add(p, m, d, 4*sum(x*x for x in w))

    def cost(p, q):
        """Of moving place p to place q."""
        x = (*points[q], 1.0); a, b = error[p], error[q]; k = 0; out = 0.0
        for i in range(4):
            for j in range(i, 4): out += (a[k]+b[k])*x[i]*x[j]*(1 if i == j else 2); k += 1
        return max(out, 0.0) + 1e-9*math.dist(points[p], points[q])
    stamp = [0]*len(points)
    heap = [(cost(p, q), p, q, 0, 0) for e in edges for p, q in (tuple(e), tuple(e)[::-1])]
    heapq.heapify(heap)

    def like(i, q):
        v = vertices[i]
        return min(twins[q], key=lambda j: math.dist(v[8:10], vertices[j][8:10]) + .25*(v[10] != vertices[j][10]))
    while heap and len(faces) > target:
        _, p, q, sp, sq = heapq.heappop(heap)
        if stamp[p] != sp or stamp[q] != sq or not around[p]: continue
        moved, flips = {}, False
        for n in around[p]:
            t = faces[n]
            if any(at[i] == q for i in t): continue        # it closes
            new = tuple(like(i, q) if at[i] == p else i for i in t)
            (a, size, _), (b, after, _) = plane(t), plane(new)
            if after < 1e-9 or sum(x*y for x, y in zip(a, b)) < .2*size*after: flips = True; break
            moved[n] = new
        if flips: continue
        for n in list(around[p]):
            for i in faces[n]: around[at[i]].discard(n)
            if n in moved:
                faces[n] = moved[n]
                for i in moved[n]: around[at[i]].add(n)
            else: del faces[n]
        error[q] = [x+y for x, y in zip(error[p], error[q])]; stamp[p] += 1; stamp[q] += 1
        for r in {at[i] for n in around[q] for i in faces[n]} - {q}:
            heapq.heappush(heap, (cost(q, r), q, r, stamp[q], stamp[r])); heapq.heappush(heap, (cost(r, q), r, q, stamp[r], stamp[q]))
    return list(faces.values())


def surface(record, refs, share):
    """A simpler XSurface: its 68 bytes and its refs (at within the record). None if it cannot be made."""
    verts, rigid, tris = refs.get(32), refs.get(40), refs.get(12)
    if set(refs) != {12, 32, 40} or rigid.count != 1: return None
    raw = bytes(verts.data); points = list(VERTEX.iter_unpack(raw)); flat = struct.unpack(f'<{tris.count*3}H', tris.data)
    faces = list(zip(flat[::3], flat[1::3], flat[2::3]))
    kept = simplify(points, faces, max(8, round(len(faces)*share)))
    if not kept: return None
    order = {}
    for t in kept:
        for i in t: order.setdefault(i, len(order))
    data = b''.join(raw[32*i:32*i+32] for i in order); index = b''.join(struct.pack('<3H', *(order[i] for i in t)) for t in kept)
    x = bytearray(record); struct.pack_into('<2H', x, 4, len(order), len(kept))
    r = bytearray(rigid.data); struct.pack_into('<2H', r, 2, len(order), len(kept))
    return bytes(x), {32: replace(verts, count=len(order), size=len(data), data=data, refs=[], pos=-1),
                      40: replace(rigid, data=bytes(r), pos=-1, refs=list(rigid.refs)),
                      12: replace(tris, count=len(kept), size=len(index), data=index, refs=[], pos=-1)}, len(kept)


def add_levels(header, copies):
    """The XModel record of a PC model with simpler versions added, or None when it has some already, is light or cannot
    be simplified. copies: how many of it the map places."""
    h = bytearray(header.data); refs = {r.at: r.target for r in header.refs}
    surfaces, materials, bounds = refs.get(32), refs.get(36), refs.get(220)
    lods, count = struct.unpack_from('<H', h, 216)[0], h[6]
    if lods != 1 or not surfaces or not materials or not bounds or surfaces.count != count or count * 3 > 255: return None
    own = [{r.at - 68*i: r.target for r in surfaces.refs if 68*i <= r.at < 68*i + 68} for i in range(count)]
    if any(not isinstance(o.get(12), Span) for o in own): return None
    full = sum(o[12].count for o in own)
    if full < MIN_TRIANGLES or full * copies < MIN_TOTAL: return None
    far, shown, first = struct.unpack_from('<f2H', h, 40)
    if first or shown != count: return None
    size = struct.unpack_from('<f', h, 188)[0]
    starts = [d for d in (max(least, near * size) for near, least in zip(NEAR, LEAST)) if d < .8 * far]
    records, links = [bytes(surfaces.data)], list(surfaces.refs)
    ends = [*starts, far]; made = 0
    for share in SHARES[:len(starts)]:
        new = [surface(records[0][68*i:68*i+68], own[i], share) for i in range(count)]
        if not all(new): return None
        made += 1
        for i, (record, parts, _) in enumerate(new):
            base = 68 * (made*count + i); records.append(record)
            links += [Ref(base + at, target) for at, target in parts.items()]
    if not made: return None
    for i in range(made + 1):
        if i: h[40+32*i:72+32*i] = h[40:72]; h[40+32*i+28] = i
        struct.pack_into('<f2H', h, 40 + 32*i, ends[i], count, i * count)
    h[6] = count * (made + 1); struct.pack_into('<H', h, 216, made + 1)

    def repeat(s):
        """An array with one entry for each surface, for the new surfaces too."""
        n = s.width * count
        return replace(s, count=s.count*(made+1), size=s.size*(made+1), data=bytes(s.data)*(made+1), pos=-1,
                       refs=[replace(r, at=r.at + n*i) for i in range(made + 1) for r in s.refs])
    data = b''.join(records)
    new = {32: replace(surfaces, count=len(data)//68, size=len(data), data=data, refs=links, pos=-1), 36: repeat(materials), 220: repeat(bounds)}
    return replace(header, data=bytes(h), refs=[replace(r, target=new.get(r.at, r.target)) for r in header.refs])


def placed(world):
    """How many copies of each model a map's gfxworld places: {asset: count}."""
    out, todo, seen = {}, [world.header], set()
    while todo:
        s = todo.pop()
        if s in seen: continue
        seen.add(s)
        for r in s.refs:
            if not isinstance(r.target, Asset): todo.append(r.target)
            elif s.typ == 'GfxStaticModelDrawInst': out[r.target] = out.get(r.target, 0) + 1
    return out
