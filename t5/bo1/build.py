"""Build an Xbox 360 Black Ops zone from a PC custom map's zones.

python -m bo1.build OUT.zone NAME --pc MAP.ff MAP.jsonl [--pc MOD.ff MOD.jsonl] --stock X.zone X.jsonl [...]
                    [--base X.zone X.jsonl ...] [--iwd FILE ...] [--images DIR ...] [--game PC_MAIN]

The PC zones are merged in order (the first copy of an asset wins, as the map is listed before mod.ff).
Technique sets, which hold compiled shaders, come from the stock console zones by name. References to assets
in other zones (names starting with a comma) use the console's own reference records where a stock zone has
one. Assets a base zone (one the game loads before every map, such as common_zombie) defines are written as
references too, as the stock maps do: a second definition of a loaded asset hangs the console's load.
Everything else is converted. The output is a decoded zone: T5Zone encode turns it into a fastfile.
"""
import itertools
import re
import argparse
import os
import shutil
import struct
import zipfile
import zlib
from pathlib import Path
from dataclasses import replace
import sys
from collections import Counter
from .graph import Zone, Asset, KINDS, Ref, Span, require, key
from .convert import Encoder
from .writer import Writer
from .fields import flat
from .textures import ImagePack, PackedImages, TextureSource
from .sounds import SoundSource, pack_file
from .iwi import decode
from .detail import add_levels, placed
from .rename import Rename
from .scripts import strip

TECHSET = KINDS.index('techniqueset')
IMAGE = KINDS.index('image')
MATERIAL = KINDS.index('material')
# Kinds taken from the stock console zones by name when they have them: compiled shaders.
FROM_STOCK = (TECHSET,)
# Technique sets no stock zone has, and the stock one to use instead.
# Technique sets no stock console zone has (DLC or PC only): the nearest stock one. Most add a specular slot.
TECHSET_STANDINS = {
    'mc_unlit': 'mc_unlit_replace',
    'mc_unlit_alphatest': 'mc_unlit_blend',
    'l_sm_r0c0n0_b1c1': 'l_sm_r0c0n0s0_b1c1',
    'l_sm_r0c0n0_b1c1n1': 'l_sm_r0c0n0s0_b1c1n1',
    'l_sm_r0c0n0_b1c1n1s1': 'l_sm_r0c0n0s0_b1c1n1s1',
    'l_sm_r0c0n0_t1c1n1s1': 'l_sm_r0c0n0s0_t1c1n1s1',
    'l_sm_r0c0n0s0_b1c1n1_b2c2n2s2': 'l_sm_r0c0n0s0_b1c1n1s1_b2c2n2s2',
    'wc_l_r0c0': 'wc_l_sm_r0c0',
    'wc_l_sm_b0c0n0s0sc0x0': 'wc_l_sm_b0c0n0s0x0',
    'mc_sw4_3d_unlit_flicker_alpha': 'mc_unlit_blend',      # glowing gun sights, which then glow steadily
    'wc_effect': 'wc_unlit_blend',
    'mc_effect_add_nofog': 'mc_unlit_add',
    'mc_l_b0c0n0': 'mc_l_sm_b0c0n0',
    'mc_ambient_r0c0_dfoliage': 'mc_ambient_t0c0_dfoliage',
    'mc_sm_treecanopy_spec': 'mc_sm_treecanopy',
    'mc_sm_treecanopy_sway_spec': 'mc_sm_treecanopy_sway',
    'mc_sw4_3d_neon_sign_transparent': 'mc_sw4_3d_neon_sign',
    'mc_sw4_3d_schematic_screen': 'mc_sw4_3d_schematic_screen_transparent',
    'mc_ui3d_wndb': 'mc_ui3d_wnda',
    'mc_sw4_3d_unlit_scroll_transparent': 'mc_sw4_3d_unlit_scroll',
}
# A stand-in finds its textures by the hash of their names. (PC technique set, hash) -> (hash, first letter) of its own.
COLOR_MAP = 0xa0ab1041, ord('c')
TEXTURE_STANDINS = {('mc_sw4_3d_unlit_flicker_alpha', 0x25d709f9): COLOR_MAP}
# Images whose pixels exist nowhere on this machine (the map author's own tool textures and texture combinations):
# the nearest stock console image. Stock images stream from the disc's images.pak or carry their own pixels.
IMAGE_STANDINS = {
    '~-gwindow_glass_c': '~-gglobal_window_glass_c',
    '~~-g_char_head_spec-rgb&char_~4834c592': '~~-gchar_head_spec-rgb&~-rcha~887bd195',
    '~~-g_char_ger_honorguard_body~ac8673a2': '~~-gchar_ger_honorguard_body1~db7e6b60',
    'skybox_sp_flashpoint_cloud_mask': 'skybox_sp_flashpoint_sunset_cloud_mask',
    '~-gblockout_asphalt_test_c': '~-gblockout_metal_test_c',
    '~-gblockout_wood_test_c': '~-gblockout_metal_test_c',
}


def simpler(name):
    """Technique sets to use for a lit one that no stock zone has: the same with fewer of its detail (d), extra (x), specular
    colour (sc), specular (s) and normal (n) maps, fewest left out first, then blended (b) for added (a), then with sun
    shadows (sm). A material has all the textures these need."""
    m = re.fullmatch(r'((?:mc_|wc_)?l_(?:[a-z]+_)?)([rabt]0c0)((?:d0|n0|sc0|s0|x0)+)?((?:_[a-z]+)?)', name)
    if not m: return []
    head, base, maps, tail = m[1], m[2], re.findall('d0|n0|sc0|s0|x0', m[3] or ''), m[4]
    order = ['d0', 'x0', 'sc0', 's0', 'n0']; out = []
    for left_out in range(len(maps) + 1):
        for gone in itertools.combinations([k for k in order if k in maps], left_out):
            for kind in (base, 'b0c0') if base == 'a0c0' else (base,): out.append(head + kind + ''.join(k for k in maps if k not in gone) + tail)
    if head.endswith('l_'): out += [head + 'sm_' + n[len(head):] for n in out]
    return out[1:]


def asset_refs(a):
    """Assets a record tree points at, in order."""
    out, seen, todo = [], set(), [a.header]
    while todo:
        s = todo.pop()
        if id(s) in seen: continue
        seen.add(id(s))
        for r in s.refs:
            if isinstance(r.target, Asset): out.append(r.target)
            else: todo.append(r.target)
    return out


LARGE_MAP = 100 << 20                            # bytes of memory from which what a map never uses is left out
HUGE_MAP = 165 << 20                             # bytes of memory from which too little is left to stream large pictures
STREAMED_KINDS = 38 << 20                        # bytes of the pictures and sounds that stay in memory, at most
RESIDENT_IMAGES = 24 << 20                       # bytes. Stock zombie maps have 13 to 27 MB
IMAGE_PACK, SOUND_PACK, MAP_PACK = 0, 3, 3       # kinds of pack, and the number of one that a zone brings


def pack_index(zone, name, kind):
    """The asset that makes the game open a pack when it loads the zone: <name>.pak for images, <name>.all.pak and
    <name>.<language>.pak for sounds."""
    text = name.encode() + b'\0'
    head = Span('PackIndex', 0, 4, 1, 12, 12, struct.pack('>3I', 0xffffffff, kind, MAP_PACK),
                refs=[Ref(0, Span('XString', 4, 1, len(text), 1, len(text), text))])
    return Asset(zone, KINDS.index('packindex'), name, [head])


SCRIPTS = ('.gsc', '.csc', '.atr')


def script_text(a, order):
    """The text of a raw file asset, from a PC ('<') or console ('>') zone."""
    body = bytes(next(r for r in a.header.refs if r.at == 8).target.data)
    if a.name.lower().endswith('.atr'): return body      # animation trees are not packed
    size, packed = struct.unpack_from(order + 'II', body)
    text = zlib.decompress(body[8:8 + packed])
    require(len(text) == size, ('script size', a))
    return text


WORD = re.compile(rb'[\w@/~&$-]+')
NAMELESS = {'xmodel', 'xanim', 'image', 'material', 'techniqueset', 'pixelshader', 'sound', 'gfxworld', 'clipmap_pvs'}


def spans_of(a, seen):
    """The records of an asset that are not in seen yet, which they are added to."""
    todo = [a.header]
    while todo:
        s = todo.pop()
        if s in seen: continue
        seen.add(s); yield s
        todo.extend(r.target for r in s.refs if not isinstance(r.target, Asset))


def words(assets):
    """Every word in the scripts, guns, entities, tables and effects among assets: what they may load by name."""
    out = set()
    for a in assets:
        if a.external or KINDS[a.kind] in NAMELESS: continue
        for s in spans_of(a, set()):
            if s.data is None: continue
            d = bytes(s.data)
            if KINDS[a.kind] == 'rawfile':
                try: d = zlib.decompress(d[8:])
                except zlib.error: pass
            out.update(WORD.findall(d.lower()))
    return out


def unused(assets, resolve, named):
    """The models, animations, materials and pictures among assets that nothing points at and no word names. A word that
    ends in _ may be the start of a name that a script puts together."""
    starts = tuple(w.decode('latin1') for w in named if w.endswith(b'_') and len(w) > 4)
    users = {}
    for a in assets:
        for d in asset_refs(a): users.setdefault(resolve(d).identity, set()).add(a)
    drop = lambda a: KINDS[a.kind] in ('xmodel', 'xanim', 'material', 'image') and not a.external \
        and a.name.lower().encode('latin1', 'replace') not in named and not a.name.lower().startswith(starts)
    maybe, gone = [a for a in assets if drop(a)], set()
    while new := [a for a in maybe if a not in gone and users.get(a.identity, set()) <= gone]: gone.update(new)
    return gone


def drop_partners(gun, known, note):
    """The game stops when a gun names an alternate or left hand gun that no zone has. (A PC author can leave one in the
    iwd as text, which the console cannot read.) Such a gun is kept without its partner."""
    definition = gun.child(8)
    for s, at, flag in (gun, 0x14, None), (definition, 0x590, 0x56a):      # altWeapon; the dual wield name and its flag
        r = next((r for r in s.refs if r.at == at), None)
        name = s.string(at).decode('latin1') if r else ''
        if not name or known(name.lower()): continue
        r.target, r.delta = replace(r.target, data=b'\0', size=1, count=1, refs=[], owner=None), 0
        if flag: s.data = bytes(s.data[:flag]) + b'\0' + bytes(s.data[flag+1:])
        note(name)


class Build:
    def __init__(self, pcs, stock, textures, base=(), from_stock=(), complete_from=None, loose_scripts=(), sounds=None, name='map', shaders=()):
        self.shaders = list(shaders)      # (zone, layout) of more stock zones, opened only for technique sets
        self.pcs, self.stock, self.name = pcs, stock, name
        self.loose_scripts = loose_scripts
        self.unused = Counter()          # kinds of the assets left out of a large map because nothing uses them
        self.lone_guns = []              # (gun, the partner it named) for guns whose partner no zone has
        self.own_scripts = {}             # the map's versions of scripts a base zone has: name -> text
        self.complete_from = complete_from
        if complete_from is not None and getattr(complete_from, 'scripts', None):
            self.seed_scripts = list(complete_from.scripts)
        self.from_stock = FROM_STOCK + tuple(KINDS.index(k) for k in from_stock)
        self.base = {(a.kind, a.name.lower()) for z in base for a in z.assets if not a.external}
        self.base_assets = {(a.kind, a.name.lower()): a for z in base for a in z.assets if not a.external}
        stock = [*stock, *base]
        self.enc = Encoder(getattr(self, 'seed_scripts', None) or [None])   # testing: the stock map's table order
        self.enc.textures = self.textures = textures
        self.enc.sounds = self.sounds = sounds
        for z in stock: sounds and sounds.add_stock(z)
        self.stock_by_name = {}
        for z in stock:
            for a in z.assets:
                self.stock_by_name.setdefault((a.kind, a.name.lower()), a)   # exact: ',x' is a reference record
        self.alias = {}         # PC asset -> the asset written in its place
        self.log = Counter()

    def stock_asset(self, kind, name):
        return self.stock_by_name.get((kind, name.lower()))

    def in_base(self, kind, name):
        return (kind, name.lstrip(',').lower()) in self.base

    def pc_pixels(self, a):
        """Whether the PC image file of a exists and decodes."""
        blob = self.textures.read(a.name)
        if blob is None: return False
        try:
            decode(blob, bytes(a.header.data)[5]); return True
        except (LookupError, ValueError, AssertionError):
            return False

    @staticmethod
    def inline_pixels(a):
        load = next((r.target for r in a.header.refs if r.at == 0), None)
        return load is not None and load.data is not None and struct.unpack_from('<I', load.data, 8)[0] != 0

    def reference(self, a):
        """A reference record for a (',name'): its console header with only the name kept."""
        name = a.name.lstrip(',').encode()
        text = b',' + name + b'\0'
        if a.kind == IMAGE:
            # Not encoded: that would look up the image's pixels. The console GfxImage is 156 bytes, name at 148.
            r = next(r for r in a.header.refs if r.at == 44)
            named = replace(r, at=148, delta=0, target=replace(r.target, data=text, size=len(text), count=len(text),
                                                              refs=[], owner=None))
            header = replace(a.header, data=bytes(156), size=156, width=156, refs=[named], owner=None)
            return Asset(a.zone, a.kind, ',' + name.decode(), [header])
        e = self.enc.encode(a.header)
        refs = [r for r in e.refs if not isinstance(r.target, Asset) and r.target.data is not None
                and bytes(r.target.data[r.delta:]).split(b'\0', 1)[0].lstrip(b',') == name]
        require(len(refs) == 1, ('no name field', a))
        t = refs[0].target
        named = replace(refs[0], delta=0, target=replace(t, data=text, size=len(text), count=len(text), refs=[], owner=None))
        header = replace(e, data=bytes(e.size), refs=[named], owner=None)
        return Asset(a.zone, a.kind, ',' + name.decode(), [header])

    def choose(self, a):
        """The asset written for a, which may be a stock console one."""
        if a in self.alias: return self.alias[a]
        out = a
        if a.kind == TECHSET:
            name = a.name.lstrip(',')
            want = [a.name, name] if a.external else [name, ',' + name]
            want += [TECHSET_STANDINS[name]] if name in TECHSET_STANDINS else []
            if not name.startswith(('mc_', 'wc_')):
                # Unprefixed (materials ported from World at War): the console's model or world technique set,
                # by whether a model draws with it.
                pre = ['mc_', 'wc_'] if name in self.model_techsets() else ['wc_', 'mc_']
                want += [p + name for p in pre] + [',' + p + name for p in pre]
            want = sorted(want, key=lambda n: not (n.startswith(',') and self.in_base(TECHSET, n)))
            find = lambda: next((s for n in want if (s := self.stock_asset(TECHSET, n))), None)
            out = find()
            while out is None and self.shaders:
                for s in Zone(*self.shaders.pop(0)).assets:
                    if s.kind == TECHSET: self.stock_by_name.setdefault((TECHSET, s.name.lower()), s)
                out = find()
            if out is None: out = next((s for n in simpler(name) if (s := self.stock_asset(TECHSET, n))), None)
            require(out is not None, ('no stock technique set', a.name))
            self.log['techset from stock' if out.name.lstrip(',') == name else 'techset stand-in'] += 1
        elif a.kind in self.from_stock and (s := self.stock_asset(a.kind, a.name)):
            out = s; self.log[KINDS[a.kind] + ' from stock'] += 1
        elif a.external and not self.in_base(a.kind, a.name) and (s := self.stock_asset(a.kind, a.name[1:])):
            # A reference to an asset no base zone has would load as an empty record: use a full stock definition.
            out = s; self.log['stock definition for unresolved reference'] += 1
        elif a.external and (s := self.stock_asset(a.kind, a.name)):
            out = s; self.log['stock reference'] += 1
        elif a.external and self.in_base(a.kind, a.name):
            # Written as the PC record it would carry the PC header (for an image, pixels looked up and missing):
            # a reference needs only its name.
            out = self.reference(a); self.log['reference to base zone'] += 1
        elif a.kind == IMAGE and not a.external and not self.inline_pixels(a) and not self.pc_pixels(a) \
                and (s := self.stock_asset(a.kind, a.name) or self.stock_asset(a.kind, IMAGE_STANDINS.get(a.name, ''))):
            # No usable PC pixels anywhere, but a stock console image of that name, or a stand-in.
            out = s; self.log['image from stock (no PC pixels)' if s.name == a.name else 'image stand-in'] += 1
        elif not a.external and self.in_base(a.kind, a.name):
            if KINDS[a.kind] == 'rawfile' and a.name.lower().endswith(SCRIPTS): self.keep_script(a.name, script_text(a, '<'))
            out = self.stock_asset(a.kind, ',' + a.name) or self.reference(a)
            self.log['reference to base zone'] += 1
        if out.external and not self.in_base(out.kind, out.name) and KINDS[out.kind] == 'material':
            # Defined in a zone this build does not have (a DLC map's): the base zones' default material.
            name = 'mc/mtl_default' if out.name.lstrip(',').startswith('mc/') else '$default'
            print(f'  warning: material {out.name} is in no zone here: drawn with {name}', file=sys.stderr)
            out = self.stock_asset(out.kind, ',' + name) or self.reference(self.base_assets[(out.kind, name.lower())])
            self.log['material stand-in for a missing zone'] += 1
        if out.external and not self.in_base(out.kind, out.name):
            self.log['UNRESOLVED reference (loads empty)'] += 1
            print(f'  warning: {KINDS[out.kind]} {out.name} is not in a base zone', file=sys.stderr)
        self.alias[a] = out
        return out

    def rename_configstrings(self, a):
        """The console loads its configstring table as configStrings_360_<map>_<mode>.csv; the PC zone has the _pc_ one."""
        if a.kind != KINDS.index('stringtable') or a.zone.xenon or '/configstrings_pc_' not in a.name.lower():
            return
        e = self.enc.encode(a.header)
        r = next(r for r in e.refs if r.at == 0)
        text = bytes(r.target.data).replace(b'_pc_', b'_360_', 1)
        named = replace(r, target=replace(r.target, data=text, size=len(text), count=len(text), owner=None))
        self.enc.overrides[a.header] = replace(e, refs=[named if x is r else x for x in e.refs])
        self.log['configstrings renamed for the console'] += 1

    def order(self):
        """Every asset to write, dependencies first, one per identity."""
        roots, done, by_id = [], set(), {}
        for z in self.pcs:
            for a in z.roots:
                by_id.setdefault(a.identity, a)

        def visit(a, depth=0):
            require(depth < 200, ('asset cycle', a))
            first = by_id.setdefault(a.identity, a)
            if first is not a:
                self.alias[a] = self.choose(first); a = first
            c = self.choose(a)
            if c in done: return
            if self.complete_from is None: self.rename_configstrings(c)
            done.add(c)
            for d in asset_refs(c): visit(d, depth + 1)
            roots.append(c)
        for z in self.pcs:
            for a in z.roots:
                # The console has its own menus and HUD. A PC map's are laid out for a mouse, and their records differ.
                if KINDS[a.kind] in ('menulist', 'menu'): self.log['PC menu left out'] += 1
                else: visit(a)
        for a in self.loose_rawfiles(by_id):
            visit(a); self.log['script from iwd'] += 1
        guns = {c.name.lstrip(',').lower() for c in roots if KINDS[c.kind] == 'weapon' and not c.external}
        for c in roots:
            if KINDS[c.kind] == 'weapon' and not c.external and not c.zone.xenon:
                drop_partners(c.header, lambda n: n in guns or self.in_base(c.kind, n), lambda n: self.lone_guns.append((c.name, n)))
        def needs():
            seen = set()
            return STREAMED_KINDS + sum(s.size for a in roots if KINDS[a.kind] not in ('image', 'sound') and not a.external for s in spans_of(a, seen))
        if self.complete_from is None and needs() > LARGE_MAP:
            named = words([*roots, *self.base_assets.values()]).union(*(WORD.findall(t.lower()) for t in self.own_scripts.values()))
            gone = unused(roots, lambda a: self.alias.get(a, a), named)
            roots = [a for a in roots if a not in gone]
            self.unused = Counter(KINDS[a.kind] for a in gone)
            if needs() > HUGE_MAP: self.textures.max_streamed = 512
        self.log['MB estimated'] = needs() >> 20
        if self.complete_from is None and needs() < HUGE_MAP:
            copies = Counter()
            for a in roots:
                if KINDS[a.kind] == 'gfxworld':
                    for m, n in placed(a).items(): copies[self.alias.get(m, m)] += n
            for a, n in copies.items():
                if a.external or a.zone.xenon or a not in roots: continue
                if new := add_levels(a.header, n): a.spans[0] = new; self.log['models with simpler versions added'] += 1
        if self.complete_from is not None:
            # Testing against a stock map: add every stock asset the build lacks (the console's own configstring
            # table among them), and drop the converted PC configstring table it replaces.
            have = {c.identity for c in roots}
            roots = [c for c in roots if not (KINDS[c.kind] == 'stringtable' and '/configstrings_pc_' in c.name.lower())]
            for a in self.complete_from.roots:
                if a.identity not in have:
                    for d in asset_refs(a): require(d.external or d.identity in have, ('stock asset needs', d))
                    roots.append(a); have.add(a.identity); self.log['added from stock map'] += 1
        return roots

    def keep_script(self, name, text):
        """The console keeps the base zone's script when a map brings one of the same name, so the map's goes into a
        file of its own, which CoD Xe loads in its place."""
        text, k = strip(text.rstrip(b'\0')), name.lower().replace('\\', '/')
        base = self.base_assets[(KINDS.index('rawfile'), name.lower())]
        if k in self.own_scripts or text == strip(script_text(base, '>').rstrip(b'\0')): return
        require(re.fullmatch(r'[\w-]+(/[\w-]+)*\.\w+', k), ('script name', name))
        self.own_scripts[k] = text; self.log['own version of a stock script'] += 1

    def loose_rawfiles(self, by_id):
        """Scripts the PC game loads from the map's iwd: the console has no loose files, so each one the zones lack
        becomes a raw file asset, made like a PC one (a copy of the zone's first raw file with this name and text)."""
        template = next((a for z in self.pcs for a in z.roots if KINDS[a.kind] == 'rawfile' and not a.external
                         and {r.at for r in a.header.refs} >= {0, 8}), None)
        out = []
        for name, text in self.loose_scripts:
            if template is None or key(template.kind, name) in by_id: continue
            if self.in_base(template.kind, name):
                self.keep_script(name, text); continue
            text = text.rstrip(b'\0') + b'\0'
            packed = zlib.compress(text)
            buf = text if name.lower().endswith('.atr') else struct.pack('<II', len(text), len(packed)) + packed + b'\0'
            text_name = name.encode() + b'\0'
            h = template.header
            refs = []
            for r in h.refs:
                v = text_name if r.at == 0 else buf
                refs.append(replace(r, target=replace(r.target, data=v, size=len(v), count=len(v), refs=[])))
            hdr = replace(h, data=struct.pack('<iIi', -1, len(buf) - 1, -1), refs=refs)
            out.append(replace(template, name=name, spans=[hdr] + [r.target for r in refs]))
        return out

    def model_techsets(self):
        """Names of the technique sets of materials that PC models use."""
        if getattr(self, '_model_techsets', None) is None:
            names = set()
            for z in self.pcs:
                for a in z.assets:
                    if KINDS[a.kind] != 'xmodel': continue
                    for m in asset_refs(a):
                        if KINDS[m.kind] == 'material':
                            names |= {t.name.lstrip(',') for t in asset_refs(m) if t.kind == TECHSET}
            self._model_techsets = names
        return self._model_techsets

    def techset_absent(self, material_out, techset):
        """Console technique slots the technique set lacks."""
        sz, al, lv = flat('xb', 'MaterialTechniqueSet')
        at = {o for p, o, s, k in lv if p.startswith('techniques[')}
        have = {r.at for r in techset.header.refs if r.at in at}
        return tuple(i for i, o in enumerate(sorted(at)) if o not in have)

    def prepare(self, roots):
        """Encode everything once, so the script string table is complete before the writer lays it out."""
        enc = self.enc
        orig_material = enc.material

        def material(s, absent=()):
            ts = next((r.target for r in s.refs if r.at == 176 and isinstance(r.target, Asset)), None)
            if ts is not None:
                full = self.alias.get(ts, ts)
                if full.external:
                    # A reference record has no techniques of its own: its slots are those of the definition.
                    full = self.base_assets.get((full.kind, full.name[1:].lower())) or \
                        self.stock_asset(full.kind, full.name[1:]) or full
                    require(not full.external, ('technique set definition not found', ts.name))
                absent = self.techset_absent(s, full)
                table = next((r.target for r in s.refs if r.at == 180), None)
                if table is not None and table.data is not None and any(n == ts.name for n, _ in TEXTURE_STANDINS):
                    e = enc.encode(table); rows = bytearray(e.data)
                    for at in range(0, len(rows), 16):
                        new = TEXTURE_STANDINS.get((ts.name, struct.unpack_from('>I', rows, at)[0]))
                        if new: struct.pack_into('>IB', rows, at, *new)
                    enc.overrides[table] = replace(e, data=bytes(rows))
            return orig_material(s, absent)
        enc.material = material
        seen = set()
        for i, a in enumerate(roots):
            progress(20 + 60 * i // len(roots))
            todo = [a.header]
            while todo:
                s = todo.pop()
                if id(s) in seen: continue
                seen.add(id(s))
                e = enc.encode(s)
                todo.extend(r.target for r in e.refs if not isinstance(r.target, Asset))

    def streamable(self, roots):
        """Names of the images that only the world and models show. The game picks a streamed image's size by how near
        those are, so images of effects, menus and overlays stay in memory."""
        resolve = lambda a: self.alias.get(a, a)
        near, other = set(), set()
        for a in roots:
            kind = KINDS[a.kind]
            if kind == 'material': continue
            for m in map(resolve, asset_refs(a)):
                if KINDS[m.kind] == 'material': (near if kind in ('xmodel', 'gfxworld') else other).add(m.identity)
                elif m.kind == IMAGE: other.add(m.identity)
        shown, kept = set(), {name for kind, name in other}
        for a in roots:
            if KINDS[a.kind] == 'material':
                (shown if a.identity in near and a.identity not in other else kept).update(resolve(i).identity[1] for i in asset_refs(a) if i.kind == IMAGE)
        return shown - kept

    def fit(self, roots):
        """Halve the largest images that stay in memory while they take more than stock maps' do."""
        tex = self.textures
        for limit in (512, 256):
            if sum(n for n, side, smaller in tex.resident.values()) <= RESIDENT_IMAGES: return
            before, tex.max_size = tex.max_size, limit
            for s, (n, side, smaller) in list(tex.resident.items()):
                if side > limit and smaller:
                    self.enc.memo[s] = tex.image(s); self.log[f'images in memory reduced to {limit}'] += 1
            tex.max_size = before

    def run(self):
        roots = self.order()
        if self.sounds: self.sounds.add_banks([a for a in roots if KINDS[a.kind] == 'sound' and not a.external and not a.zone.xenon])
        self.textures.streamed = self.streamable(roots)
        self.prepare(roots)
        progress(80); self.fit(roots)
        if self.sounds and self.sounds.pack_data: roots.insert(0, pack_index(self.pcs[0], self.name + '_snd', SOUND_PACK))
        if self.textures.pack and self.textures.pack.entries:
            roots.insert(0, pack_index(self.pcs[0], self.name, IMAGE_PACK))
            self.log['streamed images'] = len(self.textures.pack.first)
        progress(90)
        w = Writer(self.enc.encode, resolve=lambda a: self.alias.get(a, a))
        data = w.finish(roots, self.enc.scripts, total_size=True)   # stock sizes count the delay data too
        self.log.update(KINDS[a.kind] for a in roots)
        return data


def progress(percent):
    """How much of this build is done, for the window."""
    if os.environ.get('PC2XB3_WINDOW') and percent > progress.last: progress.last = percent; print('@progress', percent, flush=True)


progress.last = 0


def main(argv):
    p = argparse.ArgumentParser()
    p.add_argument('out'); p.add_argument('name')
    p.add_argument('--pc', nargs=2, action='append', required=True)
    p.add_argument('--was', help="the map's name in the PC files, when NAME is a new one")
    p.add_argument('--stock', nargs=2, action='append', default=[])
    p.add_argument('--shaders', nargs=2, action='append', default=[], help='a stock zone to open only for shaders the others lack')
    p.add_argument('--base', nargs=2, action='append', default=[])
    p.add_argument('--complete-from', type=int, metavar='N',
                   help='testing: add every asset of the Nth --stock zone that the build lacks')
    p.add_argument('--from-stock', action='append', default=[], choices=KINDS,
                   help='also take this asset kind from the stock zones by name (for testing against a stock map)')
    p.add_argument('--iwd', action='append', default=[])
    p.add_argument('--images', action='append', default=[])
    p.add_argument('--game')
    p.add_argument('--extra-images', nargs=3, action='append', default=[], metavar=('ZONE', 'LAYOUT', 'PACK'), help='a downloadable console map, for images the PC files lack')
    p.add_argument('--encoder', help='XMA2 stream encoder, made from the Xbox 360 SDK. Without it the map\'s own sounds are silent')
    p.add_argument('--audio-cache', default='.cache/bo1/audio', help='folder for encoded sounds')
    p.add_argument('--summary', help='file for a few lines about what could not be converted')
    p.add_argument('--max-image', type=int, help='largest image side kept (mip levels dropped above it)')
    a = p.parse_args(argv)
    pcs = [Zone(ff, js) for ff, js in a.pc]
    stock = [Zone(z, js) for z, js in a.stock]
    base = [Zone(z, js) for z, js in a.base]
    tex = TextureSource(archives=a.iwd, loose=a.images, game=a.game, max_size=a.max_image)
    tex.extra = [PackedImages(*x) for x in a.extra_images]
    loose = []
    for path in a.iwd:
        with zipfile.ZipFile(path) as z:
            loose += [(n, z.read(n)) for n in z.namelist() if n.lower().endswith(SCRIPTS)]
    if a.was and a.was != a.name:
        new = Rename(a.was, a.name)
        print(f'  renamed: {sum(map(new.zone, pcs))}')
        loose = [(new.name(n.encode('latin1')).decode('latin1'), new.script(t)) for n, t in loose]
    b = Build(pcs, stock, tex, base, a.from_stock, stock[a.complete_from] if a.complete_from is not None else None,
              loose, SoundSource(a.encoder, a.audio_cache, a.iwd, a.game), a.name, a.shaders)
    tex.pack = ImagePack(Path(a.out).with_name(a.name + '.pak'))
    done = False
    progress(15)
    try:
        data = b.run(); done = True
    finally:
        tex.close(); tex.pack.close(done)
    with open(a.out, 'wb') as f: f.write(data)
    scripts = Path(a.out).with_name('scripts')
    shutil.rmtree(scripts, ignore_errors=True)
    for name, text in b.own_scripts.items():
        f = scripts / name
        f.parent.mkdir(parents=True, exist_ok=True); f.write_bytes(text)
    for kind, entries in (('all', b.sounds.pack_data), ('english', [])):
        pack = Path(a.out).with_name(f'{a.name}_snd.{kind}.pak')
        pack.unlink(missing_ok=True)
        if b.sounds.pack_data: pack.write_bytes(pack_file(entries))      # the game opens both
    print(f'{a.out}: {len(data)} bytes, {len(b.enc.scripts)} script strings')
    for k, v in sorted({**b.log, **b.sounds.log, 'silent sounds': len(b.sounds.silent)}.items()): print(f'  {k}: {v}')
    if os.environ.get('IMAGE_REPORT'):
        with open(os.environ['IMAGE_REPORT'], 'w') as f:
            for r in sorted(tex.sizes, reverse=True): f.write('%d\t%s\t%dx%d\t%08x\t%d\n' % r)
    if tex.shrunk: print(f'  images reduced to {a.max_image} by dropping mip levels: {tex.shrunk}')
    if a.summary:
        lines = []
        own, silent = b.sounds.log.get("the map's own sounds", 0), b.sounds.silent
        if b.log['PC menu left out']: lines.append(f"{b.log['PC menu left out']} of the map's own menus are left out: they are made for the PC")
        if b.unused: lines.append(f"{b.unused['xmodel']} models, {b.unused['xanim']} animations and {b.unused['image']} pictures that nothing in the map uses are left out to save memory")
        if n := b.log['models with simpler versions added']: lines.append(f'{n} models the map has many of get simpler versions for far away, so the console can keep up')
        if b.lone_guns: lines.append(f"{len(b.lone_guns)} guns lost their left hand or alternate gun, which the map's files lack: " + ', '.join(g for g, _ in b.lone_guns[:4]) + (' and more' if len(b.lone_guns) > 4 else ''))
        if b.own_scripts: lines.append(f"{len(b.own_scripts)} of the game's scripts are replaced by the map's own")
        if own: lines.append(f"{own} of the map's own sounds were converted")
        if silent and not b.sounds.encoder:
            lines.append(f"warning: {len(silent)} of the map's own sounds are silent, because the Xbox 360 SDK's encoder is not there")
        elif silent:
            lines.append(f'{len(silent)} sounds could not be converted and are silent: ' + ', '.join(f'{n} ({w})' for n, w in silent[:3]) + (' and more' if len(silent) > 3 else ''))
        if tex.copied: lines.append(f'{len(tex.copied)} pictures came from the downloadable maps')
        if tex.missing:
            lines.append(f'{len(tex.missing)} pictures were not found and are left plain: '
                         + ', '.join(n for n, _ in tex.missing[:4]) + (' and more' if len(tex.missing) > 4 else ''))
        with open(a.summary, 'w', encoding='utf8') as f: f.write('\n'.join(lines))
    if tex.missing:
        print(f'  placeholder images: {len(tex.missing)}')
        for n, why in tex.missing: print(f'    {n} ({why})')


if __name__ == '__main__':
    main(sys.argv[1:])
