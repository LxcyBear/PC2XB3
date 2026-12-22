"""Build an Xbox 360 Black Ops zone from a PC custom map's zones.

python -m bo1.build OUT.zone NAME --pc MAP.ff MAP.jsonl [--pc MOD.ff MOD.jsonl] --stock X.zone X.jsonl [...]
                    [--iwd FILE ...] [--images DIR ...] [--game PC_MAIN]

The PC zones are merged in order (the first copy of an asset wins, as the map is listed before mod.ff).
Technique sets, which hold compiled shaders, come from the stock console zones by name. References to assets
in other zones (names starting with a comma) use the console's own reference records where a stock zone has
one. Everything else is converted. The output is a decoded zone: T5Zone encode turns it into a fastfile.
"""
import argparse
import struct
import sys
from collections import Counter
from .graph import Zone, Asset, KINDS, require
from .convert import Encoder
from .writer import Writer
from .fields import flat
from .textures import TextureSource

TECHSET = KINDS.index('techniqueset')
MATERIAL = KINDS.index('material')
# Kinds taken from the stock console zones by name when they have them: compiled shaders, and sound banks,
# whose audio is in console formats.
FROM_STOCK = (TECHSET, KINDS.index('sound'))
# Technique sets no stock zone has, and the stock one to use instead.
TECHSET_STANDINS = {'mc_unlit': 'mc_unlit_replace'}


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


class Build:
    def __init__(self, pcs, stock, textures):
        self.pcs, self.stock = pcs, stock
        self.enc = Encoder([None])
        self.enc.textures = textures
        self.stock_by_name = {}
        for z in stock:
            for a in z.assets:
                self.stock_by_name.setdefault((a.kind, a.name.lower()), a)   # exact: ',x' is a reference record
        self.alias = {}         # PC asset -> the asset written in its place
        self.log = Counter()

    def stock_asset(self, kind, name):
        return self.stock_by_name.get((kind, name.lower()))

    def choose(self, a):
        """The asset written for a, which may be a stock console one."""
        if a in self.alias: return self.alias[a]
        out = a
        if a.kind == TECHSET:
            name = a.name.lstrip(',')
            want = [a.name, name] if a.external else [name, ',' + name]
            want += [TECHSET_STANDINS[name]] if name in TECHSET_STANDINS else []
            out = next((s for n in want if (s := self.stock_asset(TECHSET, n))), None)
            require(out is not None, ('no stock technique set', a.name))
            self.log['techset from stock' if out.name.lstrip(',') == name else 'techset stand-in'] += 1
        elif a.kind in FROM_STOCK and (s := self.stock_asset(a.kind, a.name)):
            out = s; self.log[KINDS[a.kind] + ' from stock'] += 1
        elif a.external and (s := self.stock_asset(a.kind, a.name)):
            out = s; self.log['stock reference'] += 1
        self.alias[a] = out
        return out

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
            done.add(c)
            for d in asset_refs(c): visit(d, depth + 1)
            roots.append(c)
        for z in self.pcs:
            for a in z.roots: visit(a)
        return roots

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
                absent = self.techset_absent(s, self.alias.get(ts, ts))
            return orig_material(s, absent)
        enc.material = material
        seen = set()
        for a in roots:
            todo = [a.header]
            while todo:
                s = todo.pop()
                if id(s) in seen: continue
                seen.add(id(s))
                e = enc.encode(s)
                todo.extend(r.target for r in e.refs if not isinstance(r.target, Asset))

    def run(self):
        roots = self.order()
        self.prepare(roots)
        w = Writer(self.enc.encode, resolve=lambda a: self.alias.get(a, a))
        data = w.finish(roots, self.enc.scripts)
        self.log.update(KINDS[a.kind] for a in roots)
        return data


def main(argv):
    p = argparse.ArgumentParser()
    p.add_argument('out'); p.add_argument('name')
    p.add_argument('--pc', nargs=2, action='append', required=True)
    p.add_argument('--stock', nargs=2, action='append', default=[])
    p.add_argument('--iwd', action='append', default=[])
    p.add_argument('--images', action='append', default=[])
    p.add_argument('--game')
    a = p.parse_args(argv)
    pcs = [Zone(ff, js) for ff, js in a.pc]
    stock = [Zone(z, js) for z, js in a.stock]
    tex = TextureSource(archives=a.iwd, loose=a.images, game=a.game)
    b = Build(pcs, stock, tex)
    try:
        data = b.run()
    finally:
        tex.close()
    with open(a.out, 'wb') as f: f.write(data)
    print(f'{a.out}: {len(data)} bytes, {len(b.enc.scripts)} script strings')
    for k, v in sorted(b.log.items()): print(f'  {k}: {v}')
    if tex.missing:
        print(f'  placeholder images: {len(tex.missing)}')
        for n, why in tex.missing: print(f'    {n} ({why})')


if __name__ == '__main__':
    main(sys.argv[1:])
