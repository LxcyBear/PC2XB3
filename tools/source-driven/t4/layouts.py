"""Structure layouts of both platforms, from `clang -fdump-record-layouts`. python -m t4.layouts PC.lay XBOX.lay"""
import json,re,sys
from pathlib import Path
F=Path(__file__).with_name('layouts.json')
def parse(path):
    recs={}; cur=None
    for l in open(path):
        if 'Dumping AST Record' in l: cur=None; continue
        m=re.match(r'\s*(\d+)(?::([\d-]+))? \| ( *)(.*)$',l)
        z=re.match(r'\s*\| \[sizeof=(\d+).*align=(\d+)',l)
        if z:
            if cur: cur[1]['size']=int(z[1]);cur[1]['align']=int(z[2]);recs.setdefault(cur[0],cur[1])
            cur=None; continue
        if not m: continue
        at,bits,ind,txt=int(m[1]),m[2],len(m[3]),m[4].rstrip()
        if cur is None:
            cur=(re.sub(r'^(struct|union|class) ','',txt).split('::')[-1] if 'unnamed' not in txt else txt,dict(union=txt.startswith('union'),fields=[])); continue
        if ind!=2: continue
        t,n=txt.rsplit(' ',1)
        t=re.sub(r'\b(struct|union|enum) ','',t); t=re.sub(r'\bT4(Xenon)?::','',t)
        cur[1]['fields'].append([n,at,t] if not bits else [n,at,t,bits])
    return recs
if __name__=='__main__':
    F.write_text(json.dumps({'pc':parse(sys.argv[1]),'xbox':parse(sys.argv[2])},separators=(',',':')))
else:
    D=json.loads(F.read_text()); PC,XB=D['pc'],D['xbox']
