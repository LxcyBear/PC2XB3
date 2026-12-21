"""Black Ops structure layouts of both platforms, from `clang -fdump-record-layouts-complete`.

python -m bo1.layouts T5.lay T5Xenon.lay   (writes layouts.json next to this file)

The Xbox 360 dump also holds the PC records (T5Xenon_Assets.h is compiled with T5_Assets.h), so each
platform keeps only the records of its own namespace, plus the namespace-free ones.
"""
import json, re, sys
from pathlib import Path
F = Path(__file__).with_name('layouts.json')

def parse(path, ns):
    recs = {}; cur = None
    for l in open(path, encoding='utf8', errors='replace'):
        if 'Dumping AST Record' in l: cur = None; continue
        m = re.match(r'\s*(\d+)(?::([\d-]+))? \| ( *)(.*)$', l)
        z = re.match(r'\s*\| \[sizeof=(\d+).*align=(\d+)', l)
        if z:
            if cur and cur[0] is not None:
                cur[1]['size'] = int(z[1]); cur[1]['align'] = int(z[2]); recs.setdefault(cur[0], cur[1])
            cur = None; continue
        if not m: continue
        at, bits, ind, txt = int(m[1]), m[2], len(m[3]), m[4].rstrip()
        if cur is None:
            full = re.sub(r'^(struct|union|class) ', '', txt)
            space = full.rsplit('::', 1)[0] if '::' in full and 'unnamed' not in full.split('::')[0] else ''
            keep = space.split('::')[0] in (ns, '') if space else True
            name = (full.split('::')[-1] if 'unnamed' not in full else full) if keep else None
            cur = (name, dict(union=txt.startswith('union'), fields=[])); continue
        if ind != 2: continue
        if txt.endswith(')') and ('(anonymous at' in txt or '(unnamed at' in txt):
            # An anonymous member: its type names the header it came from, which differs per platform.
            t, n = txt, '_anon'
        else:
            t, n = txt.rsplit(' ', 1)
        t = re.sub(r'\b(struct|union|enum) ', '', t); t = re.sub(r'\bT5(Xenon)?::', '', t)
        cur[1]['fields'].append([n, at, t] if not bits else [n, at, t, bits])
    return recs

if __name__ == '__main__':
    F.write_text(json.dumps({'pc': parse(sys.argv[1], 'T5'), 'xbox': parse(sys.argv[2], 'T5Xenon')}, separators=(',', ':')))
else:
    D = json.loads(F.read_text()); PC, XB = D['pc'], D['xbox']
