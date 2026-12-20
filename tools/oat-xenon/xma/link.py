"""A small linker for the XMA encoder: our object files + the SDK's xmaencoder.lib -> a Windows x64 program.

It means that nobody needs a compiler. It only does what this one program needs: COFF x64 objects and archives,
five relocation types, imports by name, and dropping whatever is not referenced.
"""
import struct
from pathlib import Path

BASE, PAGE, FILE = 0x140000000, 0x1000, 0x200
CODE, READ, WRITE = 0x60000020, 0x40000040, 0xC0000040


class Section:
    def __init__(self, obj, name, data, size, flags, relocs):
        self.obj, self.name, self.data, self.size, self.flags, self.relocs = obj, name, data, size, flags, relocs
        self.align = 1 << max(0, (flags >> 20 & 15) - 1)
        self.at = None


class Object:
    def __init__(self, blob, label):
        self.label = label
        machine, count, _, table, symbols, _, _ = struct.unpack_from('<2H3I2H', blob)
        if machine != 0x8664: raise ValueError(f'{label} is not an x64 object')
        strings = table + 18*symbols
        def text(raw):
            if raw[:4] == bytes(4):
                at = strings + struct.unpack_from('<I', raw, 4)[0]
                return blob[at:blob.index(0, at)].decode('latin1')
            return raw.rstrip(b'\0').decode('latin1')
        self.sections = []
        for i in range(count):
            head = blob[20+40*i:60+40*i]
            size, raw, rel, _, nrel, _, flags = struct.unpack_from('<4I2HI', head, 16)
            if flags & 0x01000000: raise ValueError('extended relocation table')
            relocs = [struct.unpack_from('<2IH', blob, rel+10*k) for k in range(nrel)]
            data = None if flags & 0x80 else blob[raw:raw+size]
            self.sections.append(Section(self, head[:8].rstrip(b'\0').decode('latin1'), data, size, flags, relocs))
        self.symbols = {}; i = 0
        while i < symbols:
            raw = blob[table+18*i:table+18*i+18]
            value, number, _, kind, extra = struct.unpack_from('<IhH2B', raw, 8)
            weak = struct.unpack_from('<I', blob, table+18*i+18)[0] if kind == 105 else None
            self.symbols[i] = (text(raw[:8]), value, number, kind, weak)
            i += 1 + extra


def members(blob):
    """(name, bytes) of every x64 object in a .lib. An import record gives (DLL name, symbol)."""
    at, names = 8, b''
    while at < len(blob):
        head = blob[at:at+60]; size = int(head[48:58]); data = blob[at+60:at+60+size]
        name = head[:16].decode('latin1').strip(); at += 60 + size + (size & 1)
        if name == '//': names = data
        elif data[:8] == b'\0\0\xff\xff\0\0\x64\x86':
            symbol, dll = data[20:].split(b'\0')[:2]; yield dll.decode()[:-4].lower(), symbol.decode()
        elif name != '/' and data[:2] == b'\x64\x86':
            if name[0] == '/': o = int(name[1:]); name = names[o:].split(b'\0')[0].split(b'/\n')[0].decode('latin1')
            yield name, data


def link(objects, library, imports, out, entry='startup'):
    """objects: paths. imports: {dll: [symbol, ...]}."""
    origin = {s: dll for dll, symbols in imports.items() for s in symbols}
    pool = []
    for name, data in members(library):
        if isinstance(data, str): origin.setdefault(data, name)
        else: pool.append(Object(data, name))
    offered = {}
    for o in pool:
        for name, value, number, kind, _ in o.symbols.values():
            if kind == 2 and (number > 0 or number == 0 and value): offered.setdefault(name, o)
    start = Section(None, '', b'', 0, 0, []); start.at = 0
    symbols, loaded = {'__ImageBase': (start, 0)}, set()       # name: (section, offset)
    def load(o):
        if o in loaded: return
        loaded.add(o)
        for name, value, number, kind, _ in o.symbols.values():
            if kind != 2 or name in symbols: continue
            if number > 0: symbols[name] = (o.sections[number-1], value)
            elif number == 0 and value: symbols[name] = (Section(o, '.bss', None, value, 0xC0500080, []), 0)
    for path in objects: load(Object(Path(path).read_bytes(), Path(path).name))

    def find(o, index):
        """A (section, offset) pair, or the name of an import."""
        name, value, number, kind, weak = o.symbols[index]
        if kind != 2 and number > 0: return o.sections[number-1], value
        if name not in symbols and name in offered: load(offered[name])
        if name in symbols: return symbols[name]
        if (name[6:] if name.startswith('__imp_') else name) in origin: return name
        if weak is not None: return find(o, weak)
        raise ValueError(f'unresolved symbol {name} in {o.label}')

    live, order, todo, used = {start}, [], [symbols[entry][0]], {}
    def mark(s):
        if s in live: return
        live.add(s); order.append(s); todo.append(s)
    mark(todo.pop())
    while todo:
        s = todo.pop()
        for _, index, _ in s.relocs:
            t = find(s.obj, index)
            if isinstance(t, str): used.setdefault(t.removeprefix('__imp_'), None)
            else: mark(t[0])
        if not todo:                  # unwind records of the functions that stayed
            for o in sorted(loaded, key=lambda o: o.label):
                for p in o.sections:
                    if p.name == '.pdata' and p not in live and p.relocs:
                        t = find(o, p.relocs[0][1])
                        if t[0] in live: mark(p)

    # .text with one jump per import, then .rdata with the import tables, .pdata and .data.
    used = sorted(used); dlls = sorted({origin[n] for n in used})
    groups = [('.text', CODE, []), ('.rdata', READ, []), ('.pdata', READ, []), ('.data', WRITE, [])]
    for s in order:
        g = 0 if s.flags & 0x20 else 2 if s.name == '.pdata' else 3 if s.flags & 0x80000000 else 1
        groups[g][2].append(s)
    up = lambda v, a: (v + a - 1) // a * a
    images, rva = [], PAGE
    thunks, slots = {}, {}
    for name, flags, parts in groups:
        buf = bytearray()
        for s in parts:
            buf += bytes(up(len(buf), s.align) - len(buf)); s.at = rva + len(buf)
            buf += bytes(s.size) if s.data is None else s.data
        if name == '.text':
            for n in used: thunks[n] = rva + len(buf); buf += b'\xff\x25' + bytes(6)
        if name == '.rdata':
            buf += bytes(up(len(buf), 16) - len(buf)); tables = len(buf)
            buf += bytes(20*(len(dlls)+1)); rows = []
            for dll in dlls:
                own = [n for n in used if origin[n] == dll]; hints = []
                for n in own: buf += bytes(len(buf) & 1); hints.append(rva+len(buf)); buf += b'\0\0' + n.encode() + b'\0'
                label = rva + len(buf); buf += dll.encode() + b'.dll\0'
                pair = []
                for _ in range(2):
                    buf += bytes(up(len(buf), 8) - len(buf)); pair.append(rva + len(buf))
                    buf += b''.join(struct.pack('<Q', h) for h in hints) + bytes(8)
                for k, n in enumerate(own): slots[n] = pair[1] + 8*k
                rows.append(struct.pack('<5I', pair[0], 0, 0, label, pair[1]))
            buf[tables:tables+20*len(rows)] = b''.join(rows); directory = (rva+tables, 20*(len(dlls)+1))
        images.append((name, flags, rva, buf)); rva += up(len(buf) or 1, PAGE)

    for name, _, start, buf in images:
        if name == '.text':
            for n, at in thunks.items(): struct.pack_into('<i', buf, at-start+2, slots[n]-at-6)
    for (_, _, parts), (_, _, start, buf) in zip(groups, images):
        for s in parts:
            for place, index, kind in s.relocs:
                t = find(s.obj, index)
                if isinstance(t, str): target = slots[t[6:]] if t.startswith('__imp_') else thunks[t]
                else: target = t[0].at + t[1]
                p = s.at + place; o = p - start
                if kind == 1: struct.pack_into('<Q', buf, o, struct.unpack_from('<Q', buf, o)[0] + BASE + target)
                elif kind == 3: struct.pack_into('<I', buf, o, struct.unpack_from('<I', buf, o)[0] + target)
                elif 4 <= kind <= 9: struct.pack_into('<i', buf, o, struct.unpack_from('<i', buf, o)[0] + target - p - kind)
                else: raise ValueError(f'relocation type {kind}')
    pdata = images[2]
    rows = (bytes(pdata[3][i:i+12]) for i in range(0, len(pdata[3]), 12))
    pdata[3][:] = b''.join(sorted(rows, key=lambda r: struct.unpack('<I', r[:4])))

    images = [i for i in images if i[3]]
    head = FILE*2; table, body, at = b'', b'', head
    for name, flags, start, buf in images:
        raw = up(len(buf), FILE)
        table += struct.pack('<8s6I2HI', name.encode(), len(buf), start, raw, at, 0, 0, 0, 0, flags)
        body += bytes(buf).ljust(raw, b'\0'); at += raw
    sizes = {n: up(len(b), FILE) for n, _, _, b in images}
    directories = [(0, 0)]*16; directories[1] = directory
    if pdata[3]: directories[3] = (pdata[2], len(pdata[3]))
    optional = struct.pack('<H2B5IQ2I6H4I2H4Q2I', 0x20B, 14, 0, sizes['.text'], len(body)-sizes['.text'], 0,
                           symbols[entry][0].at + symbols[entry][1], PAGE, BASE, PAGE, FILE, 6, 0, 0, 0, 6, 0, 0,
                           rva, head, 0, 3, 0x8100, 1 << 20, 1 << 12, 1 << 20, 1 << 12, 0, 16)
    optional += b''.join(struct.pack('<2I', *d) for d in directories)
    dos = b'MZ' + bytes(58) + struct.pack('<I', 64)
    pe = b'PE\0\0' + struct.pack('<2H3I2H', 0x8664, len(images), 0, 0, 0, len(optional), 0x23)
    Path(out).write_bytes((dos + pe + optional + table).ljust(head, b'\0') + body)
