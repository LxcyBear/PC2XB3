"""Black Ops PC asset graph to Xbox 360 records.

Records whose layouts pair field by field (bo1.fields) convert generically. Platform-specific records get their
own rule here as each is worked out against the stock zones, which hold the same assets on both platforms.
"""
import struct
import zlib
from dataclasses import replace
from . import scripts as gsc
from . import xanim
from . import materials
from . import models
from . import world
from .fields import convert, plan, native_scripts, known, flat
from .graph import Ref, Span, require


def swap(data, pattern='w'):
    """Byte-swap a buffer. Each letter is a four-byte group: w = word, h = two halves, l/t = low/high half only,
    b = bytes. 'u16' swaps halfwords throughout."""
    b = bytearray(data)
    if pattern == 'u16':
        require(len(b) % 2 == 0, 'odd halfword buffer')
        b[::2], b[1::2] = b[1::2], b[::2]
        return b
    require(len(b) % (4*len(pattern)) == 0, (len(b), pattern))
    for i in range(0, len(b), 4):
        ch = pattern[(i//4) % len(pattern)]
        if ch == 'w': b[i:i+4] = b[i:i+4][::-1]
        if ch in 'hl': b[i:i+2] = b[i:i+2][::-1]
        if ch in 'ht': b[i+2:i+4] = b[i+2:i+4][::-1]
    return b


BYTES = {'snd_align_char', 'XString', 'const char', 'char', 'unsigned char', 'std::uint8_t', 'uint8_t', 'raw_byte', 'byte'}
HALVES = {'std::uint16_t', 'uint16_t', 'unsigned short', 'short', 'std::int16_t', 'int16_t', 'ScriptString', 'raw_uint16'}
XSIZE = {'GfxTexture': 52}
RUNTIME_ALIGN = {}
# Pointers to data the console version does not have: (record, offset in the PC record).
NO_XBOX = {('XModelCollSurf_s', 0), ('XSurface', 36), ('XSurface', 44)}
# Arrays of script strings that the headers type as plain halves: (record, field).
SCRIPT_ARRAYS = {('WeaponVariantDef', 'hideTags'), ('WeaponDef', 'notetrackSoundMapKeys'), ('WeaponDef', 'notetrackSoundMapValues')}
# Records whose layouts are the same but whose arrays the two header sets nest differently: swap pattern.
SAME_LAYOUT = {'XBoneInfo': 'wwwwwwwwwwb', 'PhysGeomInfo': 'w'}
# Packed RGBA colours are stored byte-reversed on the console: (record, field).
COLOURS = {('FxElemVisStateSample', 'base.color'), ('FxElemVisStateSample', 'amplitude.color')}


def offsets(t, wanted):
    """Offsets in the PC record t of the named fields (including all array elements)."""
    sz, al, leaves = flat('pc', t)
    return {o for p, o, n, k in leaves if any(p == f or p.startswith(f + '[') or p.startswith(f + '.') for f in wanted)}


class Encoder:
    def __init__(self, scripts):
        self.scripts = scripts            # output script string table, grows on demand
        self.ids = {s: i for i, s in enumerate(scripts)}
        self.maps = {}
        self.overrides = {}
        self.memo = {}
        self.textures = None     # bo1.textures.TextureSource, for images
        self.sounds = None       # bo1.sounds.SoundSource, for sound banks

    def sid(self, zone):
        m = self.maps.get(zone)
        if m is None:
            def m(i, t=zone.scripts):
                s = t[i] if t else None
                if s is None: return 0
                n = self.ids.get(s)
                if n is None:
                    n = self.ids[s] = len(self.scripts); self.scripts.append(s)
                return n
            self.maps[zone] = m
        return m

    def encode(self, s):
        if s in self.overrides: return self.overrides[s]
        if s.owner is None: return s
        e = self.memo.get(s)
        if e is None: e = self.memo[s] = self.native(s) if s.owner.zone.xenon else self.pc(s)
        return e

    def native(self, s):
        """An Xbox record taken as it is, with its script strings renumbered for the output table."""
        if s.data is None: return s
        w, at = native_scripts(s.typ)
        if not at: return s
        n = self.sid(s.owner.zone); d = bytearray(s.data)
        for i in range(0, len(d), w):
            for o in at:
                v = struct.unpack_from('>H', d, i+o)[0]
                struct.pack_into('>H', d, i+o, n(v))
        return replace(s, data=d)

    def xanim(self, s):
        require(s.count == 1, ('xanim array', s))
        kids = {r.at: r.target for r in s.refs if r.at is not None and r.target.data is not None and r.at >= 64}
        head, new = xanim.convert(bytes(s.data), {o: bytes(k.data) for o, k in kids.items()}, self.sid(s.owner.zone))
        for o, d in new.items():
            k = kids[o]
            self.overrides[k] = replace(k, typ='ScriptString' if o == xanim.NAMES else k.typ, data=d, size=len(d), count=len(d) // k.width)
        return replace(s, data=head)

    def material(self, s, absent=()):
        head, order = materials.header(bytes(s.data), absent)
        refs = []
        for r in s.refs:
            if r.at is None: refs.append(r); continue
            at = {176: 112, 180: 116, 184: 120, 188: 124}.get(r.at)
            if at is None and r.at == 0: at = 0
            require(at is not None, ('material pointer', r.at))
            if r.at == 188:
                if not order: continue
                rows = bytes(r.target.data)
                new = b''.join(bytes(swap(rows[8*e:8*e+8])) for e in order)
                self.overrides[r.target] = replace(r.target, data=new, size=len(new), count=len(order))
            refs.append(replace(r, at=at))
        return replace(s, data=head, size=128, width=128, refs=refs)

    def gfxworld(self, s):
        """Overrides for GfxWorld children whose PC types say too little: layer data, light grid rows and the
        run-time visibility arrays."""
        kids = {r.at: r.target for r in s.refs if r.at is not None}
        at = lambda name: next(iter(offsets('GfxWorld', [name])))
        layer = kids.get(at('draw.vld.data'))
        if layer is not None and layer.data is not None:
            self.overrides[layer] = replace(layer, data=bytes(swap(layer.data)))
        rows, starts = kids.get(at('lightGrid.rawRowData')), kids.get(at('lightGrid.rowDataStart'))
        if rows is not None and rows.data is not None and starts is not None:
            st = [struct.unpack_from('<H', starts.data, i)[0] for i in range(0, len(starts.data), 2)]
            self.overrides[rows] = replace(rows, data=world.light_grid_rows(bytes(rows.data), st))
        for name in ('dpvs.smodelVisData', 'dpvs.surfaceVisData', 'dpvs.smodelVisDataCameraSaved', 'dpvs.surfaceVisDataCameraSaved'):
            for o in offsets('GfxWorld', [name]):
                v = kids.get(o)
                if v is not None and v.data is None:
                    n = world.vis_bits(v.size)
                    self.overrides[v] = replace(v, typ='raw_uint128', align=128, width=4, count=n // 4, size=n)

    def pc(self, s):
        t, b = s.typ, s.data
        if t in BYTES: return s
        if b is not None and t == 'ScriptString':
            n = self.sid(s.owner.zone)
            return replace(s, data=b''.join(struct.pack('>H', n(struct.unpack_from('<H', b, i)[0])) for i in range(0, len(b), 2)))
        if b is not None and t in HALVES: return replace(s, data=bytes(swap(b, 'u16')))
        if t.endswith('*'): return replace(s, data=bytes(swap(b)))
        if b is None:                   # run-time storage, cleared by the loader
            w = XSIZE.get(t) or (plan(t)[1] if known('pc', t) else s.width)
            return replace(s, width=w, size=w*s.count, align=RUNTIME_ALIGN.get(t, s.align))
        if t == 'XAnimParts': return self.xanim(s)
        # Root motion: a part header of one half and two bytes, then frames as byte or half vectors.
        # These are loaded in pieces: a 4-byte head, then the rest of the record as a continuation.
        if t in ('XAnimPartTrans', 'XAnimDeltaPartQuat'):
            d = bytearray(b); d[0:2] = d[1::-1][:2]
            d[4:] = swap(d[4:]) if len(d) > 4 else b''
            return replace(s, data=bytes(d))
        if t in ('XAnimPartTransFrames', 'XAnimDeltaPartQuatDataFrames'): return replace(s, data=bytes(swap(b)))
        if t == 'ByteVec': return s
        if t == 'UShortVec': return replace(s, data=bytes(swap(b, 'u16')))
        if t == 'Material': return self.material(s)
        if t == 'GfxImage' and self.textures is not None:
            return self.textures.image(s)
        if t in ('LoadedSound', 'StreamedSound') and self.sounds is not None: return self.sounds.convert(s)
        if t in SAME_LAYOUT: return replace(s, data=bytes(swap(b, SAME_LAYOUT[t])))
        if t == 'GfxWorldVertex': return replace(s, data=world.vertices(bytes(b)))
        if t == 'GfxStaticModelDrawInst':
            d = world.model_placements(bytes(b))
            return replace(s, data=d, width=44, size=len(d), refs=[replace(r, at=r.at // 76 * 44 + 32) for r in s.refs if r.at is not None and r.at % 76 == 56] + [r for r in s.refs if r.at is None])
        if t == 'GfxWorld': self.gfxworld(s)
        if t == 'GfxPackedVertex': return replace(s, data=models.vertices(bytes(b)))
        if t == 'XQuat2': return replace(s, typ='short[2]', data=bytes(swap(b, 'u16')))   # 2D delta rotation frames
        if t == 'XSurfaceTri16': return replace(s, typ='unsigned short', data=bytes(swap(b, 'u16')), width=2, count=s.count*3)
        if t in materials.TABLES:
            return replace(s, data=bytes(swap(b, materials.TABLES[t])), align=16 if t == 'MaterialConstantDef' else s.align)
        a, w, ops, ptr = plan(t)
        require(a == s.width, ('record width', s, a))
        refs = []
        for r in s.refs:
            if r.at is None: refs.append(r); continue
            o = ptr.get(r.at % a)
            if o is None:
                require((t, r.at % a) in NO_XBOX, ('unmapped pointer', s, r.at % a)); continue
            refs.append(replace(r, at=r.at//a*w+o))
        if t == 'RawFile':
            # Compressed raw files (scripts) start with their uncompressed and compressed sizes, in the
            # platform's byte order, then zlib data and a terminating zero.
            # Scripts are stripped of comments, developer blocks and blanks, as the stock console ones are.
            name = s.string(0).lower() if any(r.at == 0 for r in s.refs) else b''
            for r in s.refs:
                v = r.target.data if r.at == 8 else None
                if v is not None and len(v) >= 11 and struct.unpack_from('<I', v, 4)[0] == len(v) - 9 and v[8] == 0x78:
                    if name.endswith((b'.gsc', b'.csc')):
                        body = gsc.pack(gsc.strip(zlib.decompress(bytes(v[8:-1])).rstrip(b'\0')) + b'\0')   # text, then its zero, as stock
                        struct.pack_into('<I', b := bytearray(b), 4, len(body) - 1)   # len excludes the final zero
                    else:
                        body = struct.pack('>II', *struct.unpack_from('<II', v)) + bytes(v[8:])
                    self.overrides[r.target] = replace(r.target, data=body, size=len(body), count=len(body))
        scripts = [f for r, f in SCRIPT_ARRAYS if r == t]
        if scripts:
            at = offsets(t, scripts)
            n = self.sid(s.owner.zone)
            for r in s.refs:
                if r.at is not None and r.at % a in at and r.target.data is not None:
                    v = r.target.data
                    self.overrides[r.target] = replace(r.target, data=b''.join(
                        struct.pack('>H', n(struct.unpack_from('<H', v, i)[0])) for i in range(0, len(v), 2)))
        d = convert(t, b, self.sid(s.owner.zone))
        if t == 'cplane_s':
            # The console stores the sign bits of each normal, which the PC leaves for its loader to fill,
            # and 8 on axial planes (type 0-2), as measured on every plane of the stock zombie_theater.
            for i in range(0, len(d), w):
                n = struct.unpack_from('>3f', d, i)
                d[i+17] = sum(1 << k for k in range(3) if n[k] < 0) | (8 if d[i+16] < 3 else 0)
        colours = [f for r, f in COLOURS if r == t]
        if colours:
            # convert() keeps byte arrays in order; the console wants each 4-byte colour reversed.
            # These records have the same layout on both platforms, so PC offsets are Xbox offsets.
            require(a == w, ('colour record layouts differ', t))
            starts = {o & ~3 for o in offsets(t, colours)}
            for i in range(0, len(d), w):
                for o in starts:
                    d[i+o:i+o+4] = d[i+o:i+o+4][::-1]
        if self.sounds is not None:
            if t == 'SoundFile': d = self.sounds.file(s, d)
            if t == 'snd_alias_t': d = self.sounds.aliases(s, d)
            if t == 'SndBank': d = self.sounds.pack(s.string(0).decode('latin1'), d)
        return replace(s, data=bytes(d), size=len(d), width=w, refs=refs)
