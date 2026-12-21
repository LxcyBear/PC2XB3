"""Build validated layouts for all local game and map fastfiles, cached by content hash.

index_zones.py pc|xbox PATTERN FILE...   -> .cache/zones/<sha>.zone/.jsonl, .cache/zones/index.json
Originals are read-only. A file that does not pass the layout observer is reported, not used.
"""
import hashlib, json, os, struct, subprocess, sys, zlib
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
out=Path('.cache/zones'); out.mkdir(exist_ok=True)
def unpack(path):
    b=path.read_bytes()
    if b[:8]==b'IWffu100': return zlib.decompress(b[12:])
    if b[:8]==b'IWff0100' and b[12:20]==b'IWffs100':
        # Signed (multiplayer) fast file: a 0x2000 byte signature header, then 2 MiB pieces of the zlib stream,
        # each after a 0x2000 byte block of hashes.
        pos,parts=0x200c,[]
        while pos<len(b): pos+=0x2000; parts.append(b[pos:pos+0x200000]); pos+=0x200000
        return zlib.decompress(b''.join(parts))
    raise ValueError(f'container {b[:8]}')
def one(a):
    family,path=a
    try:
        src=hashlib.sha256(path.read_bytes()).hexdigest()
        z=unpack(path); h=hashlib.sha256(z).hexdigest()
        zone=out/(h+'.zone'); lay=out/(h+'.jsonl')
        if not zone.exists():
            t=zone.with_suffix('.tmp'); t.write_bytes(z); os.replace(t,zone)
        if not lay.exists():
            r=subprocess.run(['node','tools/oat-xenon/schema/observe.mjs',family,zone,lay],capture_output=True,text=True)
            if r.returncode:
                zone.unlink(); e=[l for l in r.stderr.splitlines() if 'Error' in l or 'Last root' in l]
                return str(path),dict(error=' '.join(e)[:400],source=src)
        return str(path),dict(family=family,source=src,zone=h,size=len(z))
    except Exception as e: return str(path),dict(error=repr(e)[:300])
idx=out/'index.json'
index=json.loads(idx.read_text()) if idx.exists() else {}
fam={'pc':'T4','xbox':'T4Xenon'}[sys.argv[1]]
jobs=[(fam,Path(p).resolve()) for p in sys.argv[2:]]
with ThreadPoolExecutor(4) as ex:
    for p,r in ex.map(one,jobs):
        index[p]=r; print(Path(p).name,r.get('error') or f"{r['zone'][:8]} {r['size']>>20}MB",flush=True)
idx.write_text(json.dumps(index,indent=1))
