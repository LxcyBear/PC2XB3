"""Field-wise PC to Xbox conversion driven by the two compiled structure layouts.

A leaf is (path, offset, size, kind): n = scalar or pointer, s = ScriptString index.
Fields pair by path. Fields that exist on one platform only are listed in DROP/ADD,
so an unexpected layout difference is an error rather than silent loss.
"""
import re, struct
from functools import lru_cache
from .layouts import PC, XB
from .graph import require

PRIM={'char':1,'signed char':1,'unsigned char':1,'uint8_t':1,'_Bool':1,'bool':1,'raw_byte16':1,'raw_byte128':1,'cbrushedge_t':1,'const char':1,
      'short':2,'unsigned short':2,'int16_t':2,'uint16_t':2,'ScriptString':2,'std::int16_t':2,'std::uint16_t':2,'std::uint8_t':1,'LeafBrush':2,'r_index_t':2,'raw_uint16':2,
      'int':4,'unsigned int':4,'float':4,'long':4,'unsigned long':4,'uint32_t':4,'raw_uint128':4,'raw_uint':4,'raw_float':4,
      'XString':1,'UShortVec':6,'ByteVec':3,'XSurfaceTri16':6,'vec2_t':8,'vec3_t':12,'vec4_t':16,'long long':8,'unsigned long long':8,'uint64_t':8,'__int64':8}
WORDS={'vec2_t','vec3_t','vec4_t'}
DROP={'XModelLodInfo':{'lod','smcIndexPlusOne','smcAllocBits','unused'},'XModelCollSurf_s':{'collTris','numCollTris'},
      'XModel':{'bad','streamInfo.pad'},'XSurface':{'zoneHandle','baseTriIndex','baseVertIndex','vb0','indexBuffer'},'GfxWorld':{'streamInfo','vd.worldVb','vld.layerVb'},'GfxStaticModelDrawInst':{'*'},'XAnimParts':{'isDefault'}}
ADD={'XModel':{'streamInfo.highMipBounds'},'GfxWorld':{'streamInfo','vd.worldVb','vld.layerVb','indexBuffer'},'srfTriangles_t':{'topMipMins','topMipMaxs'},'FxEffectDef':{'padding'},'XSurface':{'vb0','indexBuffer'},'BrushWrapper':{'pad'},'XAnimParts':{'pad','boneCount'},'ComPrimaryLight':{'_pad'}}

# Script strings that the structure dump types as plain halves.
STRINGS={'pathnode_t':{'constant.'+f for f in ('targetname','script_linkName','script_noteworthy','target','animscript')}}

def norm(t): return t.replace('const ','').strip()

@lru_cache(None)
def flat(D,t):
    recs=PC if D=='pc' else XB
    if '(*)' in t: return 4,4,(('',0,4,'n'),)
    t0=t; m=re.match(r'^(.*?)((?:\[\d+\])+)$',t)
    if m:
        n=1
        for k in re.findall(r'\d+',m[2]): n*=int(k)
        sz,al,lv=flat(D,m[1])
        return sz*n,al,tuple((f'[{i}]'+(p and '.'+p),o+i*sz,s,k) for i in range(n) for p,o,s,k in lv)
    if '*' in t or '(' in t and 'unnamed' not in t: return 4,4,(('',0,4,'n'),)
    t=norm(t)
    if t in recs or 'unnamed' in t:
        r=recs.get(t) or next((v for k,v in recs.items() if 'unnamed' in k and k.split('unnamed')[1].split(' ')[-1][:-1].split(':')[-2:]==t.split('unnamed')[1].split(' ')[-1][:-1].split(':')[-2:]),None)
        require(r,('layout',t0))
        if r['union']:
            sz=r['size']
            if sz==4: return 4,4,(('',0,4,'n'),)
            if sz%4==0: return sz,r['align'],tuple((f'u{i}',i,4,'n') for i in range(0,sz,4))
            return sz,r['align'],tuple((f'u{i}',i,1,'n') for i in range(sz))
        out=[]; fs=r['fields']
        for i,f in enumerate(fs):
            if len(f)==4:    # bit field storage word
                w=f[1]&~3
                if not any(x[0]==f'bits{w}' for x in out): out.append((f'bits{w}',w,4,'b'))
                continue
            nxt=min([g[1] for g in fs if g[1]>f[1]]+[r['size']])
            sz,al,lv=flat(D,f[2]) if known(D,f[2]) else (min(4,nxt-f[1]),4,(('',0,min(4,nxt-f[1]),'n'),))
            require(sz<=nxt-f[1],('overlap',t,f,sz))
            out+=[(f[0]+('.'+p if p and p[0]!='[' else p),f[1]+o,s,k) for p,o,s,k in lv]
        if t in STRINGS: out=[(p,o,s,'s' if p in STRINGS[t] else k) for p,o,s,k in out]
        return r['size'],r['align'],tuple(out)
    require(t in PRIM,('type',t))
    if t in('UShortVec','XSurfaceTri16'): return 6,2,tuple((f'[{i}]',2*i,2,'n') for i in range(3))
    if t=='ByteVec': return 3,1,tuple((f'[{i}]',i,1,'n') for i in range(3))
    if t in WORDS: return PRIM[t],4,tuple((f'[{i}]',4*i,4,'n') for i in range(PRIM[t]//4))
    return PRIM[t],min(PRIM[t],4),(('',0,PRIM[t],'s' if t=='ScriptString' else 'n'),)

def known(D,t):
    recs=PC if D=='pc' else XB
    b=norm(re.sub(r'(\[\d+\])+$','',t))
    return '*' in t or '(' in t or b in recs or b in PRIM

@lru_cache(None)
def plan(t):
    """(pc size, xbox size, copy ops, pointer map)"""
    a,al,A=flat('pc',t); b,bl,B=flat('xb',t) if t!='PhysPreset' else flat('pc',t)  # dumped Xbox names are off by one there
    X={p:(o,s,k) for p,o,s,k in B}; P={p:(o,s,k) for p,o,s,k in A}
    top=lambda s,p: any(p==d or p.startswith((d+'.',d+'[')) for d in s)
    def allowed(D,p):
        if top(D.get(norm(t),()),p): return True
        # nested in a record that has its own exceptions
        parts=p.split('.')
        return any(top(v,'.'.join(parts[i:])) for v in D.values() for i in range(len(parts)))
    ops=[]
    for p,(o,s,k) in P.items():
        if p not in X:
            require(allowed(DROP,p),('PC only field',t,p)); continue
        q,s2,k2=X[p]; require(s==s2 and k!='b' and k2!='b',('field size',t,p,s,s2,k))
        ops.append((o,q,s,k))
    for p in X: require(p in P or allowed(ADD,p),('Xbox only field',t,p))
    return a,b,tuple(ops),{o:q for o,q,s,k in ops if s==4}

@lru_cache(None)
def compiled(t):
    """index permutation for one record plus the script string positions"""
    a,b,ops,ptr=plan(t)
    perm=[]
    ss=[]
    for o,q,s,k in ops:
        for i in range(s): perm.append((q+i,o+s-1-i))
        if k=='s': ss.append((o,q))
    return a,b,perm,tuple(ss),ptr

def convert(t,data,scripts=None):
    """scripts: PC index -> output index"""
    a,b,perm,ss,ptr=compiled(t)
    require(len(data)%a==0,('length',t,len(data),a))
    n=len(data)//a
    data=bytes(data); out=bytearray(n*b)
    for q,o in perm: out[q::b]=data[o::a]
    for i in range(n):
        for o,q in ss:
            v=struct.unpack_from('<H',data,i*a+o)[0]
            struct.pack_into('>H',out,i*b+q,scripts(v))
    return out
def native_scripts(t):
    if not known('xb',t): return 0,()
    sz,al,lv=flat('xb',t)
    return sz,tuple(o for p,o,s,k in lv if k=='s')
