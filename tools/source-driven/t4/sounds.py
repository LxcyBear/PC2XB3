"""PC sound aliases, resident samples (XMA1) and loose streams (XMA2)."""
import os, struct, subprocess, tempfile, zipfile
from pathlib import Path
from .graph import Asset, Ref, Span, require, sha
from .writer import store
from xma.streams import decode, game_pcm, encode_batch

def stem(name):
    n=name.lower().replace('\\','/')
    return n[:-4] if n.endswith('.wav') else n
def name_hash(v):
    h=5381
    for c in v.lower().encode('latin1'): h=(h*65599+c)&0xffffffff
    return h or 1
def stream_hash(path):
    '''The hash a streamed SoundFile keeps: of dir\\name, backslashes, as the retail zones and CodXe r431 have it.'''
    return name_hash(path.replace('/','\\'))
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
        self.native={p.relative_to(xbox).as_posix().lower()[:-4].removeprefix('sounds/'):p for p in xbox.rglob('*') if p.suffix.lower()=='.xma'}
        self.used=set()         # stock streams the map plays: CodXe reads a map's streams from its pak alone
        self.failed={}
        self.encoders={n:(self.cache/n).is_file() for n in('encode1.exe','stream-encoder.exe')}      # built from the Xbox 360 SDK
    def pcm(self,wave,rate=None):
        i=wave.find(b'SNDS',12,2060)
        require(wave[:4]==b'RIFF','unrecognised wave')
        hz=struct.unpack_from('<I',wave,i+8 if i>0 else wave.index(b'fmt ')+12)[0]
        rate=rate or min(hz,48000)
        key=self.cache/(sha(wave)+f'-{rate}.pcm')
        if not key.exists(): store(key,game_pcm(wave,rate) if i>0 else self.plain(wave,rate))
        return key.read_bytes()
    def plain(self,wave,rate):
        '''Ordinary WAV, as dropped into a mod folder without the sound converter.'''
        _,ch,data=decode(wave,rate)
        return struct.pack('<4I',len(data),ch,rate,0)+data
    def samples(self,waves):
        """waves: {name: wave bytes}. Result: {name: LoadedSound span}"""
        out={}; todo=[]
        for n,w in waves.items():
            key=self.cache/(sha(w)+'.xma1')
            if not key.exists():
                if not self.encoders['encode1.exe']: self.failed[n]='no XMA encoder'; continue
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
        if path in self.streams: return True
        if path in self.native and path not in self.archives: self.used.add(path); return True
        if path not in self.archives: return False
        if not self.encoders['stream-encoder.exe']: self.failed[path]='no XMA encoder'; return False
        p,n=self.archives[path]
        with zipfile.ZipFile(p) as z: wave=z.read(n)
        try: self.streams[path]=self.pcm(wave,48000)
        except (ValueError,subprocess.SubprocessError) as e:
            self.failed[path]=str(e)[:120]; return False
        return True
    def stream_wave(self,path,wave):
        '''A sound the author made loaded, streamed instead: its wave comes from the map's own zone.'''
        if path in self.streams: return True
        if not self.encoders['stream-encoder.exe']: return False
        try: self.streams[path]=self.pcm(wave,48000); self.used.discard(path); return True
        except (ValueError,subprocess.SubprocessError) as e: self.failed[path]=str(e)[:120]; return False
    def where(self,path):
        '''Where the console opens a stream: the map's own under sounds\\, which CodXe r431 sends to
        <map>/sounds/ (it redirects D:\\sounds\\ only); stock streams stay where the game keeps them.'''
        return 'sounds/'+path if path in self.streams else path
    def write_pak(self,out,loose=None):
        '''Every stream the map plays, in one pak as CodXe's own conversions ship them: "PACK", 0, count, the 2 KiB
        sector size and where the data starts, then (name hash, sector, size) sorted by hash, then the files on
        sector boundaries. The hash is the one the zone keeps for each streamed sound.'''
        files={}
        names=sorted(self.streams)
        for i in range(0,len(names),24):
            part=names[i:i+24]
            for n,(xma,fmt,pcm) in zip(part,encode_batch([self.streams[n] for n in part],(self.cache/'stream-encoder.exe').resolve(),self.cache.resolve(),store),strict=True):
                files[n]=xma
                # CodXe r431 reads a map's streams from <map>/sounds/<dir>/<name>.xma; only later builds read the pak.
                if loose: store(loose/(n+'.xma'),xma)
        for n in sorted(self.used-set(files)): files[n]=self.native[n].read_bytes()
        if not files: return 0
        table=sorted((stream_hash(self.where(n)),n) for n in files)
        require(len({h for h,_ in table})==len(table),'two streams with one pak name')
        start=(20+12*len(table)+2047)&-2048
        head=bytearray(struct.pack('<4s4I',b'PACK',0,len(table),2048,start)); body=bytearray(); rows=[]
        for h,n in table:
            rows.append(struct.pack('<3I',h,len(body)>>11,len(files[n]))); body+=files[n]; body+=bytes(-len(body)&2047)
        store(out,bytes(head+b''.join(rows)).ljust(start,b'\0')+bytes(body))
        return len(table)
