"""Black Ops Xbox 360 block allocator and serializer. No input file offsets are output pointers.

The output is a decoded zone; T5Zone encrypts it into the console's fastfile."""
from __future__ import annotations

import os
import struct
import tempfile
from pathlib import Path

from .graph import (Asset, Span, Ref, TEMP, RUNTIME, DELAY, PHY_RUNTIME,
                    VIRTUAL, FOLLOW, INSERT, MASK, require, sha)

u32 = struct.Struct('>I')


def store(path, data):
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    require(not path.is_symlink(), path)
    if path.exists():
        require(sha(path.read_bytes()) == sha(data), f'Conflicting file at {path}')
        return
    with tempfile.NamedTemporaryFile(dir=path.parent, delete=False) as f:
        f.write(data)
    try:
        os.link(f.name, path)
    except FileExistsError:
        require(sha(path.read_bytes()) == sha(data), path)
    except OSError:             # exFAT and FAT32 drives have no hard links
        os.replace(f.name, path)
    finally:
        Path(f.name).unlink(missing_ok=True)


# Identical geometry is stored once and shared between models, as in the retail files.
SHARED = ('GfxPackedVertex', 'XSurfaceTri16')


class Writer:
    """Allocate new records in loader order. A reference can address a slot or an object.

    Each pointer is bound after allocating the target. A shared nonasset
    allocation follows its first use even when the original owner wasn't selected.
    An interior pointer must already have a real owner.
    """
    def __init__(self, encode=lambda s: s, resolve=lambda a: a):
        self.encode = encode
        self.resolve = resolve
        self.pos = [0]*7
        self.peak = [0]*7
        self.main = bytearray(52)
        self.delay = bytearray()
        self.addresses = {}
        self.slots = {}
        self.inserts = {}
        self.written = set()
        self.stack = []
        self.trace = []
        self.original = False
        self.directives = {}
        self.script_text = {}
        self.geometry = {}
        self.shared = 0

    def alloc(self, block, size, align):
        require(0 < align <= 65536 and not align & (align-1), align)
        at = (self.pos[block] + align-1) & -align
        require(0 <= size <= MASK-at, (block, size, at))
        self.pos[block] = at + size
        self.peak[block] = max(self.peak[block], self.pos[block])
        return (block << 29) + at + 1

    def copy(self, s, insert=False):
        require(s not in self.addresses, ('duplicate allocation', s))
        e = self.encode(s)
        addr = self.addresses[s] = self.alloc(e.block, e.size, e.align)
        if insert:
            self.inserts[s] = self.alloc(VIRTUAL, 4, 4)
        if e.block in (RUNTIME, PHY_RUNTIME):
            require(e.data is None and not e.refs, (e, 'runtime data'))
            return addr
        out = self.delay if e.block == DELAY else self.main
        if e.block == DELAY:
            out.extend(bytes((addr - 1) % (1 << 29) - len(out)))     # alignment padding: delay data is contiguous
        at = len(out)
        require(e.data is not None and e.size == len(e.data), e)
        out.extend(e.data)
        if e.typ == 'XString':
            require(e.size and not e.data[-1], e)
            self.script_text.setdefault(bytes(e.data), addr)
        fields = set()
        for r in e.refs:
            obj = r.target
            if r.at is None:
                require(not r.packed and obj.block == e.block, (e, r))
                self.copy(obj)
                continue
            require(r.at not in fields and 0 <= r.at <= e.size - 4, (e, r))
            fields.add(r.at)
            if isinstance(obj, Asset):
                target = self.resolve(obj)
                if not self.original or r.packed:
                    require(target in self.written, ('Asset order', self.stack[-1:], target))
                    val = self.slots[target]
                else:
                    val = INSERT if r.insert else FOLLOW
                    self.asset(target, addr + r.at, r.insert)
            elif obj in self.addresses:
                require(0 <= r.delta < max(1, self.encode(obj).size), ('Bad offset', e, obj, r.delta))
                val = self.inserts[obj] if r.slot else self.addresses[obj] + r.delta
                require((val-1) >> 29 != TEMP, ('Temporary alias', e, obj))
            elif obj.typ == 'XString' and not self.original:
                text = bytes(obj.data)[r.delta:]
                require(text and not r.slot, ('String', e, obj, r.delta))
                if text in self.script_text:
                    val = self.script_text[text]
                else:
                    val = FOLLOW
                    self.copy(Span('XString', VIRTUAL, 1, len(text), 1, len(text), text) if r.delta else obj)
            else:
                require(not r.delta and not r.slot, ('Missing owner', e, obj, r.delta))
                key = None
                if obj.typ in SHARED and not self.original and not r.insert:
                    g = self.encode(obj)
                    if g.data and not g.refs:
                        key = g.typ, g.block, g.align, sha(g.data)
                if key in self.geometry:
                    val = self.addresses[obj] = self.geometry[key]
                    self.shared += g.size
                else:
                    val = INSERT if r.insert else FOLLOW
                    saved = self.pos[TEMP]
                    self.copy(obj, r.insert)
                    if key: self.geometry[key] = self.addresses[obj]
                    if obj.block == TEMP:
                        self.pos[TEMP] = saved
            u32.pack_into(out, at + r.at, val)
        return addr

    def asset(self, a, field, insert):
        require(a not in self.written and len(self.stack) < 128, a)
        self.stack.append(a)
        saved = self.pos[TEMP]
        self.trace.append((len(self.main), a))
        self.copy(a.header, insert)
        self.slots[a] = self.inserts[a.header] if insert else field
        self.pos[TEMP] = saved
        self.written.add(a)
        self.stack.pop()

    def script_table(self, scripts):
        require(len(scripts) <= 65535, len(scripts))
        if not scripts:
            return
        require(scripts[0] is None, 'Missing null script string')
        self.alloc(VIRTUAL, 4*len(scripts), 4)
        for s in scripts:
            self.main.extend(u32.pack(FOLLOW if s is not None else 0))
        for s in scripts:
            if s is not None:
                require(b'\0' not in s, s)
                self.script_text[s+b'\0'] = self.alloc(VIRTUAL, len(s)+1, 1)
                self.main.extend(s+b'\0')

    def finish(self, roots, scripts, original=None, total_size=False, slack=None):
        """original preserves an existing build's ownership for incremental conversions."""
        self.original = original is not None
        require(len(roots) and len(roots) <= 200000, 'Invalid root count')
        struct.pack_into('>4I', self.main, 36, len(scripts), FOLLOW if scripts else 0, len(roots), FOLLOW)
        self.script_table(scripts)
        base = self.alloc(VIRTUAL, len(roots)*8, 4)
        aliases = set(original.aliases) if self.original else set()
        table = len(self.main)
        for i, a in enumerate(roots):
            insert = bool(a.slot) if self.original else False
            kind = a.wire_kind if self.original and a.zone.xenon and a.wire_kind is not None else a.kind
            self.main.extend(struct.pack('>II', kind, INSERT if insert else FOLLOW))
        for i, a in enumerate(roots):
            if i in aliases:
                # A root naming an asset written earlier: its pointer is that asset's slot.
                require(a in self.written, ('Alias before its asset', i, a))
                u32.pack_into(self.main, table + 8*i + 4, self.slots[a])
                continue
            self.asset(a, base + 8*i + 4, bool(a.slot) if self.original else False)
        require(len(self.delay) == self.pos[DELAY], ('Noncontiguous D3D data', self.pos, len(self.delay)))
        n = len(self.main) - 36 + (len(self.delay) if total_size else 0)
        sizes = [size + extra for size, extra in zip(self.peak, slack or [0]*7, strict=True)]
        struct.pack_into('>9I', self.main, 0, n, 0, *sizes)
        return self.main + self.delay


def replay(zone, encode=lambda s: s):
    require(zone.xenon, 'Replay requires an Xbox zone')
    w = Writer(encode)
    out = w.finish(zone.roots, zone.scripts, original=zone,
                   total_size=(u32.unpack_from(zone.data)[0]+36 == len(zone.data)),
                   slack=[declared - peak for end, peak, declared in zone.limits])
    return w, out
