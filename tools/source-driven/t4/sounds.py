"""PC sound aliases, resident samples (XMA1) and loose streams (XMA2)."""
import os, struct, subprocess, tempfile, zipfile
from pathlib import Path
from .graph import Asset, Ref, Span, require, sha
from .writer import store
from xma.streams import run_decoder, encode_batch

def stem(name):
    n=name.lower().replace('\\','/')
    return n[:-4] if n.endswith('.wav') else n
def name_hash(v):
    h=5381
    for c in v.lower().encode('latin1'): h=(h*65599+c)&0xffffffff
    return h or 1
def text(v):
    b=v.encode('latin1')+b'\0'
    return Span('XString',4,1,len(b),1,len(b),b)

class Audio:
    def __init__(self,cache,archives,xbox):
        self.cache=cache; self.archives={}; self.streams={}; self.jobs={}
        for p in archives:
            with zipfile.ZipFile(p) as z:
                for n in z.namelist():
                    if n.lower().startswith('sound/') and n.lower().endswith('.wav'): self.archives[n.lower()[6:-4]]=(p,n)
        self.native=set(p.relative_to(xbox).as_posix().lower()[:-4] for p in xbox.rglob('*') if p.suffix.lower()=='.xma')
        self.failed={}
    def pcm(self,wave,rate=None):
        i=wave.find(b'SNDS',12,2060)
        require(wave[:4]==b'RIFF','unrecognised wave')
        hz=struct.unpack_from('<I',wave,i+8 if i>0 else wave.index(b'fmt ')+12)[0]
        rate=rate or min(hz,48000)
        key=self.cache/(sha(wave)+f'-{rate}.pcm')
        if not key.exists(): store(key,run_decoder(wave,(self.cache/'decode1').resolve(),self.cache,rate) if i>0 else self.plain(wave,rate))
        return key.read_bytes()
    def plain(self,wave,rate):
        '''Ordinary WAV, as dropped into a mod folder without the sound converter.'''
        with tempfile.TemporaryDirectory(dir=self.cache) as d:
            a,b=Path(d)/'in.wav',Path(d)/'out.pcm'; a.write_bytes(wave)
            r=subprocess.run([self.cache/'decode1',a,b,str(rate)],capture_output=True,text=True,timeout=120)
            require(r.returncode==0,'decoder: '+r.stderr[-90:])
            _,_,ch,out,frames=r.stdout.split(); data=b.read_bytes()
            require(int(out)==rate and ch in '12' and len(data)==int(frames)*int(ch)*2 and data,'decoded length')
            return struct.pack('<4I',len(data),int(ch),rate,0)+data
    def samples(self,waves):
        """waves: {name: wave bytes}. Result: {name: LoadedSound span}"""
        out={}; todo=[]
        for n,w in waves.items():
            key=self.cache/(sha(w)+'.xma1')
            if not key.exists():
                try:
                    p=self.pcm(w); size,ch=struct.unpack_from('<2I',p); loop=size//(2*ch)//128*128
                    require(loop>=128,'sample shorter than one XMA subframe')
                    todo.append((key,p[:12]+struct.pack('<I',loop)+p[16:]))
                except (ValueError,subprocess.SubprocessError) as e: self.failed[n]=str(e)[:120]
        todo=list(dict(todo).items())
        while todo:
            batch=[];size=0
            while todo and size<64<<20: batch.append(todo.pop()); size+=len(batch[-1][1])
            with tempfile.TemporaryDirectory(dir=self.cache) as d:
                d=Path(d); (d/'pcm.jobs').write_bytes(b''.join(b for _,b in batch))
                exe=(self.cache/'encode1.exe').resolve(); cmd=[str(exe)]; env=dict(os.environ)
                if os.name!='nt':
                    cmd.insert(0,'wine'); env.update(WINEDEBUG='-all',WINEPREFIX=str(Path.home()/'.wine-oat'))
                require(subprocess.run(cmd,cwd=d,env=env,capture_output=True,timeout=600).returncode==0,'XMA1 encoder')
                b=(d/'xma.result').read_bytes()
            at=0
            for key,_ in batch:
                e,f,s,n=struct.unpack_from('<4I',b,at)
                require(e==0 and f==32 and n%2048==0 and s%4==0 and n,'XMA1 result')
                store(key,b[at:at+16+f+s+n]); at+=16+f+s+n
            require(at==len(b),'XMA1 trailer')
        for n,w in waves.items():
            key=self.cache/(sha(w)+'.xma1')
            if not key.exists(): continue
            b=key.read_bytes(); _,f,s,size=struct.unpack_from('<4I',b)
            rate,start,end,sub,ch=struct.unpack_from('<3I2B',b,16+16)
            p=self.pcm(w); count=struct.unpack_from('<I',p)[0]//(2*ch); hz=rate
            h=bytearray(160)
            struct.pack_into('>4I2B',h,8,size,0xffffffff,start,end,sub>>4,sub&15)
            h[92]=3; h[96]=1
            struct.pack_into('>IB',h,100,rate,ch)
            struct.pack_into('>2I',h,148,max(1,count*1000//hz),s//4)
            seek=bytearray(b[16+f:16+f+s])
            for k in range(0,s,4): seek[k:k+4]=seek[k:k+4][::-1]
            data=b[16+f+s:]
            out[n]=Span('LoadedSound',0,4,1,160,160,h,refs=[Ref(0,text(n)),Ref(4,Span('char',5,2048,size,1,size,data)),
                Ref(156,Span('unsigned int',4,4,s//4,4,s,bytes(seek)))])
        return out
    def stream(self,path):
        """True if path exists on the disc or is now queued from a PC archive."""
        if path in self.native or path in self.streams: return True
        if path not in self.archives: return False
        p,n=self.archives[path]
        with zipfile.ZipFile(p) as z: wave=z.read(n)
        try: self.streams[path]=self.pcm(wave,48000)
        except (ValueError,subprocess.SubprocessError) as e:
            self.failed[path]=str(e)[:120]; return False
        return True
    def write_streams(self,out):
        names=sorted(self.streams)
        for i in range(0,len(names),24):
            part=names[i:i+24]
            for n,(xma,fmt,pcm) in zip(part,encode_batch([self.streams[n] for n in part],(self.cache/'stream-encoder.exe').resolve(),self.cache.resolve(),store),strict=True):
                store(out/(n+'.xma'),xma)
        return len(names)
