"""Asset names per indexed zone: names(sha) -> {(kind,name)}, cached."""
import json,sys
from pathlib import Path
Z=Path('.cache/zones')
K=('xmodelpieces physpreset physconstraints destructibledef xanim xmodel material pixelshader techniqueset image sound loadedsound clipmap clipmap_pvs comworld gameworld_sp gameworld_mp mapents gfxworld lightdef uimap font menulist menu localize weapon snddriverglobals fx impactfx aitype mptype character xmodelalias rawfile stringtable packindex').split()
def names(h):
    c=Z/(h+'.names.json')
    if not c.exists():
        out=[];stack=[]
        with (Z/(h+'.jsonl')).open() as f:
            xen=json.loads(next(f))['family']=='T4Xenon'
            for l in f:
                if l[1:3] not in ('6,','7,'): continue
                e=json.loads(l)
                if e[0]==6: stack.append(e)
                else:
                    # kind comes from the innermost pending asset field
                    k=next(x[2] for x in reversed(stack) if x[1]==e[1]); out.append([k+(not xen and k>=7),e[3]])
        c.write_text(json.dumps(out))
    return [(K[k],n) for k,n in json.loads(c.read_text())]
def index(): return json.loads((Z/'index.json').read_text())
if __name__=='__main__':
    import collections
    for p,r in index().items():
        if r.get('family')!='T4' or '_load' in p: continue
        n=names(r['zone']); c=collections.Counter(k for k,_ in n)
        fw={t for k,x in n if k in('rawfile','menulist','menu') for t in('ugx','zct','_zm_','dlc3','clientscripts') if t in x.lower()}
        print(Path(p).parent.name[:14],Path(p).name,r['size']>>20,'MB',{k:c[k] for k in('xmodel','material','techniqueset','image','xanim','weapon','fx','sound','loadedsound','rawfile','menu','stringtable','impactfx') if c[k]},'inline' ,sum(x.startswith(',') for _,x in n),fw)
