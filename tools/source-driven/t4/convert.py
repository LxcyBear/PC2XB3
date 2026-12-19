"""PC asset graph to Xbox records for every non-world asset type."""
import struct
from dataclasses import replace
from .anims import Anims
from .fields import convert, plan, native_scripts, known, PRIM
from .graph import Asset, Ref, Span, KINDS, require
from .world import swap, LAYOUT

_unit={}
def unit(v):
    """PackedUnitVec: PC 8:8:8 with a scale byte, Xbox signed 10:10:10"""
    r=_unit.get(v)
    if r is None:
        k=(v>>24)+192; n=0
        for i in range(3):
            c=((v>>(8*i)&255)-127)*k/32385
            n|=(round(max(-1,min(1,c))*511)&1023)<<(10*i)
        r=_unit[v]=n
    return r

def vertices(data,width,at):
    out=bytearray(swap(data))
    for o in at:
        for i in range(o,len(data),width):
            struct.pack_into('>I',out,i,unit(struct.unpack_from('<I',data,i)[0]))
    return out

BYTES={'XString','const char','char','unsigned char','std::uint8_t'}
MATERIAL={'MaterialTextureDef','MaterialConstantDef','GfxStateBits'}
# Root motion: these records load in two parts, so the length varies.
DELTA={'XAnimPartTrans':'l','XAnimDeltaPartQuat':'l','XAnimPartTransFrames':'w','XAnimDeltaPartQuatDataFrames':'w','XQuat2':'h','vec3_t':'w'}
XSIZE={}
RUNTIME_ALIGN={'pathbasenode_t':4}
# Pointers to data the console version does not have.
NO_XBOX={('XModelCollSurf_s',0)}

class Encoder:
    def __init__(self,scripts):
        self.scripts=scripts            # output table, grows on demand
        self.ids={s:i for i,s in enumerate(scripts)}
        self.maps={}
        self.overrides={}
        self.memo={}
        self.anims=None
    def sid(self,zone):
        m=self.maps.get(zone)
        if m is None:
            def m(i,t=zone.scripts):
                s=t[i] if t else None
                if s is None: return 0
                n=self.ids.get(s)
                if n is None:
                    n=self.ids[s]=len(self.scripts); self.scripts.append(s)
                return n
            self.maps[zone]=m
        return m
    def encode(self,s):
        if s in self.overrides: return self.overrides[s]
        if s.owner is None: return s
        e=self.memo.get(s)
        if e is None: e=self.memo[s]=self.native(s) if s.owner.zone.xenon else self.pc(s)
        return e
    def native(self,s):
        if s.data is None: return s
        w,at=native_scripts(s.typ)
        if not at: return s
        n=self.sid(s.owner.zone); d=bytearray(s.data)
        for i in range(0,len(d),w):
            for o in at:
                v=struct.unpack_from('>H',d,i+o)[0]
                struct.pack_into('>H',d,i+o,n(v))
        return replace(s,data=d)
    def material(self,s):
        """The console techniques lack the PC instanced variants, float-z and colour
        shadow passes, and its state table holds only the states still referenced."""
        b=s.data
        require(len(b)==112 and b[95]<=3,'material header')
        entries=bytearray(bytes(b[32:68])+bytes(b[75:90])); entries[1]=entries[3]=255
        refs=[replace(r,at=r.at-16 if r.at else 0) for r in s.refs]
        order=[]
        for e in entries:
            if e!=255 and e not in order: order.append(e)
        counts=bytearray(b[91:96])
        for i,r in enumerate(refs):
            if r.at==92:
                bits=swap(r.target.data)
                require(not r.packed and max(order,default=-1)<b[93] and len(bits)==8*b[93],('state table',s))
                new=b''.join(bytes(bits[8*e:8*e+8]) for e in order)
                refs[i]=Ref(92,Span('GfxStateBits',4,4,len(order),8,len(new),new)) if order else None
        refs=[r for r in refs if r]
        counts[2]=len(order)
        d=bytes(b[:16])+swap(b[16:24])+bytes(255 if e==255 else order.index(e) for e in entries)+counts+swap(b[96:])
        if not order: d[92:96]=bytes(4)
        return replace(s,data=d,size=96,width=96,refs=refs)
    def pc(self,s):
        t,b=s.typ,s.data
        if t=='XAnimParts':
            if not self.anims: self.anims=Anims()
            return self.anims.encode(s.owner,self)
        if t in BYTES: return s
        if t=='GfxPackedVertex': return replace(s,data=vertices(b,32,(24,28)))
        if t=='Material': return self.material(s)
        if t in MATERIAL:
            d=bytearray(swap(b,LAYOUT[t]))
            if t=='MaterialConstantDef':
                for i in range(0,len(d),32):
                    # Materials from Call of Duty 4 tools hold the plain reflection exponent. This game wants -0.85 of it.
                    if d[i+4:i+15]==b'envMapParms' and (z:=struct.unpack_from('>f',d,i+24)[0])>0: struct.pack_into('>f',d,i+24,-.85*z)
            return replace(s,data=bytes(d),align=16 if t=='MaterialConstantDef' else s.align)
        if t.endswith('*'): return replace(s,data=swap(b))
        if t in DELTA: return replace(s,data=swap(b,DELTA[t]+'w'*(len(b)//4-1) if DELTA[t]=='l' else DELTA[t]))
        if b is None:                   # run-time storage, cleared by the loader
            w=XSIZE.get(t) or (plan(t)[1] if known('pc',t) else s.width)
            return replace(s,width=w,size=w*s.count,align=RUNTIME_ALIGN.get(t,s.align))
        a,w,ops,ptr=plan(t)
        require(a==s.width,('record width',s,a))
        refs=[]
        for r in s.refs:
            if r.at is None: refs.append(r); continue
            o=ptr.get(r.at%a)
            if o is None:
                require((t,r.at%a) in NO_XBOX,('unmapped pointer',s,r.at%a)); continue
            refs.append(replace(r,at=r.at//a*w+o))
        d=convert(t,b,self.sid(s.owner.zone))
        if t=='FxElemVisStateSample':   # packed colours
            for i in range(0,len(d),24): d[i:i+4]=d[i:i+4][::-1]
        if t=='XModel':
            x=s.child(32); n=struct.unpack_from('<H',b,44)[0]; out=bytearray()
            for i in range(n):
                v=x.child(64*i+28); c=struct.unpack(f'<{len(v.data)//4}f',v.data)
                for f,pad in ((min,-270),(max,270)): out+=struct.pack('>3f',*(f(c[k::8])+pad for k in range(3)))
            refs.append(Ref(184,Span('XModelHighMipBounds',4,4,n,24,24*n,out))); refs.sort(key=lambda r:r.at)
        return replace(s,data=d,size=len(d),width=w,refs=refs)
