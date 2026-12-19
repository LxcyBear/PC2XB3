"""Console track packing for PC XAnimParts. Root motion records convert field by field."""
import struct, subprocess
from dataclasses import replace
from pathlib import Path
from .graph import Ref, Span, require

ARRAYS=(('std::uint8_t',56,4,1,1),('std::int16_t',60,6,2,2),('int',64,8,4,4),('std::int16_t',68,-36,2,2),('std::uint8_t',72,10,1,1),('int',76,12,4,4))
class Anims:
    def __init__(self):
        exe=Path(__file__).resolve().parents[1]/'AnimEncode/bin/Release/net8.0/AnimEncode.dll'
        self.proc=subprocess.Popen(['dotnet',exe],stdin=subprocess.PIPE,stdout=subprocess.PIPE)
    def close(self):
        self.proc.stdin.write(bytes(4)); self.proc.stdin.close(); require(self.proc.wait()==0,'animation encoder')
    def flatten(self,root):
        out=bytearray()
        def walk(s):
            d=bytearray(s.data)
            for r in s.refs:
                if r.at is not None: struct.pack_into('<I',d,r.at,0xffffffff)
            out.extend(d)
            for r in s.refs: 
                require(not r.delta or r.target.typ=='XString',('animation alias',root.owner,r.target,r.delta))
                walk(replace(r.target,data=bytes(r.target.data)[r.delta:]) if r.delta else r.target)
        walk(root)
        return bytes(out)
    def encode(self,a,encoder):
        h=a.header
        names=[(s or b'') for s in a.zone.scripts]
        pc=self.flatten(h); p=self.proc
        msg=struct.pack('<2I',len(pc),len(names))+b''.join(struct.pack('<I',len(n))+n for n in names)+pc
        p.stdin.write(msg); p.stdin.flush()
        n=struct.unpack('<i',p.stdout.read(4))[0]
        if n<0: raise ValueError(p.stdout.read(-n).decode())
        x=p.stdout.read(n); d=bytearray(x[:92]); sid=encoder.sid(a.zone)
        frames=struct.unpack_from('>H',d,14)[0]; bones=d[18+11]
        refs=[]; end=len(x)
        tail=[]
        size=struct.unpack_from('>I',d,40)[0]
        w=1 if frames<256 else 2
        items=[(t,f,struct.unpack_from('>H',d,c)[0] if c>0 else struct.unpack_from('>I',d,-c)[0],width,al) for t,f,c,width,al in ARRAYS]
        items.append(('std::uint8_t' if w==1 else 'std::uint16_t',80,size,w,w))
        for t,f,count,width,al in reversed(items):
            if not count: 
                struct.pack_into('>I',d,f,0); continue
            end-=count*width
            tail.append(Ref(f,Span(t,4,al,count,width,count*width,x[end:end+count*width])))
        at=92
        src={r.at:r for r in h.refs}
        name=src[0].target; nd=bytes(name.data)[src[0].delta:]
        require(x[at:at+len(nd)]==nd,'animation name'); at+=len(nd)
        refs.append(Ref(0,replace(name,data=nd,size=len(nd),count=len(nd),pos=-1) if src[0].delta else name))
        if bones:
            b=bytearray(x[at:at+2*bones]); at+=2*bones
            for i in range(0,len(b),2):
                v=struct.unpack_from('>H',b,i)[0]; struct.pack_into('>H',b,i,sid(v) if v else 0)
            refs.append(Ref(52,Span('ScriptString',4,2,bones,2,len(b),b)))
        for o,q in((80,84),(84,88)):
            if o in src: refs.append(replace(src[o],at=q))
        return Span('XAnimParts',0,4,1,92,92,d,refs=refs+tail[::-1])
