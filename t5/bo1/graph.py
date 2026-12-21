"""Read a validated Black Ops (T5) layout against the original zone, keeping actual identities.

An address can denote an asset slot, an allocation, or a position inside an
allocation. TEMP is stack scoped, and is never an appropriate persistent key.
The layout observer supplies boundaries, not any of the production data.
"""
from __future__ import annotations

import hashlib
import json
import mmap
import struct
import sys
import zlib
from bisect import bisect_right
from dataclasses import dataclass, field
from pathlib import Path

FOLLOW, INSERT = 0xffffffff, 0xfffffffe
TEMP, RUNTIME, DELAY, PHY_RUNTIME, VIRTUAL, LARGE, PHYSICAL = range(7)
MASK = (1 << 29) - 1
# Xbox 360 numbering. The PC has no pixelshader (7) or texturelist (43), so PC kinds from 7 are one
# higher on the Xbox, and from emblemset (PC 42) two higher.
KINDS = ('xmodelpieces physpreset physconstraints destructibledef xanim xmodel material '
         'pixelshader techniqueset image sound soundpatch clipmap clipmap_pvs comworld '
         'gameworld_sp gameworld_mp mapents gfxworld lightdef uimap font menulist menu '
         'localize weapon weapondef weaponvariant snddriverglobals fx impactfx aitype mptype mpbody '
         'mphead character xmodelalias rawfile stringtable packindex xglobals ddl glasses '
         'texturelist emblemset').split()
VERSION = 473


def xbox_kind(pc):
    return pc + (pc >= 7) + (pc >= 42)


def require(test, detail):
    if not test:
        raise ValueError(detail)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def key(kind, name):
    return kind, name.removeprefix(',').lower()


@dataclass(slots=True, eq=False)
class Ref:
    # at = None for the continuation of a partially loaded record
    at: int | None
    target: Span | Asset
    delta: int = 0
    packed: bool = False
    insert: bool = False
    slot: bool = False


@dataclass(slots=True, eq=False)
class Span:
    typ: str
    block: int
    align: int
    count: int
    width: int
    size: int
    data: memoryview | bytes | None
    addr: int = 0
    pos: int = -1
    refs: list[Ref] = field(default_factory=list)
    owner: Asset | None = None

    def child(self, at):
        return next(r.target for r in self.refs if r.at == at)

    def string(self, at):
        r = next(r for r in self.refs if r.at == at)
        require(r.target.typ == 'XString', (self.typ, at, r.target.typ))
        return bytes(r.target.data[r.delta:]).split(b'\0', 1)[0]

    def __repr__(self):
        return f'<{self.typ}[{self.count}] @0x{self.addr:x} #{self.pos}>'


@dataclass(slots=True, eq=False)
class Asset:
    zone: Zone
    kind: int
    name: str = ''
    spans: list[Span] = field(default_factory=list)
    root: int = -1
    slot: int = 0
    field_ptr: int = 0
    wire_kind: int | None = None

    @property
    def identity(self):
        return key(self.kind, self.name)

    @property
    def header(self):
        return self.spans[0]

    @property
    def external(self):
        return self.name.startswith(',')

    def __repr__(self):
        return f'<{self.zone.label}:{KINDS[self.kind]} {self.name}>'


def unwrap(path, xenon):
    if path.suffix == '.zone':
        # Mapped, not read: a build can touch twenty retail zones of 200 MB each.
        with path.open('rb') as f:
            blob = mmap.mmap(f.fileno(), 0, access=mmap.ACCESS_READ)
        return blob, sha(blob)
    blob = path.read_bytes()
    require(blob[:8] == b'IWffu100' and
            struct.unpack_from('>I' if xenon else '<I', blob, 8)[0] == VERSION, path)
    decoder = zlib.decompressobj()
    data = decoder.decompress(blob[12:], 512 * 1024 * 1024 + 1)
    require(decoder.eof and not decoder.unconsumed_tail and
            not any(decoder.unused_data) and len(decoder.unused_data) < 8192, path)
    return data, sha(blob)


class Zone:
    def __init__(self, path, layout, *, label=None):
        self.path = Path(path)
        self.label = label or self.path.stem
        self.assets = []
        self.roots = []
        self.aliases = []      # root indices that refer to an asset loaded earlier
        self.by_key = {}
        self.prefix = []
        self.scripts = []
        with Path(layout).open(encoding='utf8') as f:
            h = self.info = json.loads(next(f))
            require(h['schema'] == 'T5.Layout.v1' and h['family'] in ('T5', 'T5Xenon'), path)
            self.xenon = h['family'] == 'T5Xenon'
            self.endian = '>' if self.xenon else '<'
            data, digest = unwrap(self.path, self.xenon)
            require(h['source'] == digest and h['zone'] == sha(data) and
                    h['length'] == len(data), f'Input hash mismatch for {path}')
            self.data = memoryview(data)
            self._read(f)

    def _read(self, f):
        u32 = struct.Struct(self.endian + 'I').unpack_from
        raw = self.data
        sc, ac = u32(raw, 36)[0], u32(raw, 44)[0]
        # The stack holds assets, including recursively loaded inline assets.
        slots = {}
        allocations = {}
        starts = [[] for _ in range(7)]
        spans = [[] for _ in range(7)]
        temp = []
        stack = []
        delayed = []
        active = None
        cur = None
        pending = None
        root = None
        additional = 0
        main = 52
        delay = 0
        limits = []
        seen_end = False

        def lookup(p, n=1):
            b = (p-1) >> 29
            if b == 0:
                for s in reversed(temp):
                    if s.addr <= p and p + n <= s.addr + s.size:
                        return s
            elif 0 < b < 7:
                j = bisect_right(starts[b], p) - 1
                if j >= 0:
                    s = spans[b][j]
                    if p+n <= s.addr + s.size:
                        return s
            raise ValueError(f'{self.label}: no owner for 0x{p:x} + {n}, {active} at {main}')

        def ref_at(p, value):
            span = lookup(p, 4)
            off = p-span.addr
            require(span.data is not None and u32(span.data, off)[0] == value,
                    (self.label, active, span, off, hex(value)))
            return span, off

        for line in f:
            e = json.loads(line)
            t = e[0]
            require(not seen_end, 'Data after end of layout')
            if t == 0:
                require(e[1:3] == [sc, ac], 'Root counts')
            elif t == 10:
                require(active is None and e[1] == len(self.roots) and e[4] == main, e)
                root = e[1]
                root_kind = e[2]
            elif t == 6:
                field_addr, kind, val = e[1:4]
                if not self.xenon:
                    kind = xbox_kind(kind)
                parent, off = ref_at(field_addr, val)
                if val in (FOLLOW, INSERT):
                    a = Asset(self, kind, field_ptr=field_addr)
                    if root is not None:
                        a.root = root
                        a.wire_kind = root_kind
                        self.roots.append(a)
                        root = None
                    else:
                        require(active is not None, e)
                    slots[field_addr] = a
                    parent.refs.append(Ref(off, a, insert=val == INSERT))
                    self.assets.append(a)
                    stack.append((active, cur, len(temp), True))
                    active, cur = a, None
                elif root is not None:
                    # A root that names an asset loaded earlier (Wonderland zones list the images and
                    # materials their models use this way). It is an alias, not a new asset.
                    target = slots.get(val)
                    require(target is not None and active is None, ('Root alias', e))
                    self.roots.append(target)
                    self.aliases.append(root)
                    root = None
                    stack.append((active, cur, len(temp), False))
                else:
                    require(val, ('Asset pointer', e))
                    stack.append((active, cur, len(temp), False))
            elif t == 8:
                if prev not in (6,):
                    stack.append((active, cur, len(temp), False))
            elif t == 9:
                prior, saved, start, owned = stack.pop()
                if owned:
                    require(active.name and active.spans, active)
                del temp[start:]
                active, cur = prior, saved
            elif t == 1:
                require(pending is None, (pending, e))
                pending = e
            elif t == 2:
                require(pending is not None and pending[1] != 0, e)
                if pending[1] == active.field_ptr and not active.spans:
                    active.slot = e[1]
                    slots[e[1]] = active
                else:
                    additional = e[1]
            elif t == 5:
                _, p, off, size, typ, count, width = e
                block = (p - 1) >> 29
                if off == FOLLOW:
                    require(1 <= block <= 3, e)
                    data = None
                elif off >= 1 << 31:
                    require(self.xenon and block == DELAY and off == (1 << 31) + delay, e)
                    delay += size
                    data = None
                else:
                    require(off == main and off+size <= len(raw), (self.label, e, main))
                    main += size
                    data = raw[off:main]
                s = Span(sys.intern(typ), block, pending[3] if pending else 1,
                         count, width, size, data, p, off, owner=active)
                if off >= 1 << 31 and off != FOLLOW:
                    delayed.append(s)
                if pending:
                    require(pending[2] == p, (pending, e))
                    if (active and active.spans) or (not active and pending[1]):
                        value = INSERT if additional else FOLLOW
                        parent, at = ref_at(pending[1], value)
                        parent.refs.append(Ref(at, s, insert=bool(additional)))
                        if additional:
                            allocations[additional] = s
                    pending = None
                    additional = 0
                else:
                    require(cur and cur.addr + cur.size == p, ('Continuation', cur, e))
                    cur.refs.append(Ref(None, s))
                if size:
                    if block == TEMP:
                        temp.append(s)
                    else:
                        require(not starts[block] or starts[block][-1] < p, e)
                        starts[block].append(p)
                        spans[block].append(s)
                (active.spans if active else self.prefix).append(s)
                cur = s
            elif t in (3, 4):
                parent, off = ref_at(e[1], e[2])
                if t == 3:
                    slot = allocations.get(e[2])
                    target = slot or lookup(e[2])
                    parent.refs.append(Ref(off, target, 0 if slot else e[2]-target.addr,
                                           packed=True, slot=bool(slot)))
                else:
                    target = slots.get(e[2])
                    require(target is not None, ('Unknown asset slot', e))
                    parent.refs.append(Ref(off, target, packed=True))
            elif t == 7:
                require(active.field_ptr == e[1] and e[4] == main, (active, e, main))
                active.name = e[3]
                self.by_key[active.identity] = active
                if active.header.block != TEMP:
                    active, cur, start, owned = stack.pop()
                    require(owned and len(temp) == start, e)
            elif t == 11:
                require(e[1] == len(limits), e)
                limits.append((e+[0]*5)[2:5])
            elif t == 12:
                require(main == e[1] and delay == e[2] and main + delay == len(raw), e)
                seen_end = True
            else:
                raise ValueError(('Unknown event', e))
            prev = t
        require(seen_end and not stack and pending is None and len(self.roots) == ac and
                len(limits) == 7 and [v[2] for v in limits] == self.info['sizes'], self.label)
        self.limits = limits
        self.main = main
        for s in delayed:
            s.pos = main + (s.pos & 0x7fffffff)
            s.data = raw[s.pos:s.pos+s.size]
        if sc:
            strings = self.prefix[0]
            require(strings.typ == 'XString*' and strings.count == sc, strings)
            refs = {r.at for r in strings.refs}
            self.scripts = [strings.string(i*4) if i*4 in refs else None for i in range(sc)]
