"""Re-encode embedded map images and exact-name PC archive images for Xenos."""
import io
import struct
import subprocess
import zipfile
from pathlib import Path
from PIL import Image
from .graph import Span, Ref, require, sha
from .writer import store
from .helpers import helper
from t4_iwi import decode_iwi, ARGB, L8, DXT1, DXT3, DXT5, DXN, XRGB

def halve(linear,w,h,fmt):
    """The next smaller level of an image its author saved without any: each 2x2 block averaged."""
    kind={DXT1:1,DXT3:2,DXT5:3}.get(fmt)
    if not kind or min(w,h)<512 or (w|h)&7: return None
    n=w*h//2 if kind==1 else w*h
    require(len(linear)==n,(w,h,fmt,len(linear)))
    im=Image.frombytes('RGBA',(w,h),bytes(linear),'bcn',kind)
    alpha=im.getextrema()[3]
    if kind==1 and alpha!=(255,255): return None       # cut-out textures keep the author's exact edges
    r,g,b,al=im.split(); half=(w//2,h//2)
    small=Image.merge('RGBA',[c.resize(half,Image.Resampling.BOX) for c in (r,g,b,al)])
    out=io.BytesIO(); small.save(out,format='DDS',pixel_format={1:'DXT1',2:'DXT3',3:'DXT5'}[kind])
    made=out.getvalue()[128:]
    require(len(made)==n//4,(w,h,fmt,len(made)))
    return made

def complete(linear,w,h,fmt,levels,cube=False):
    """Levels down to 1x1. Some tools leave out the smallest ones, which the console can't do without: they are made
    from the last level there is. Returns the data and its number of levels."""
    full=max(w,h).bit_length()
    if levels in (1,full): return linear,levels
    edge,unit={ARGB:(1,4),XRGB:(1,4),L8:(1,1),DXT1:(4,8),DXT3:(4,16),DXT5:(4,16),DXN:(4,16)}[fmt]
    size=lambda n: max(1,((w>>n)+edge-1)//edge)*max(1,((h>>n)+edge-1)//edge)*unit
    faces=6 if cube else 1
    if levels>full: return linear[:sum(map(size,range(full)))*faces],full
    if cube: return linear[:size(0)*6],1
    data=bytes(linear); last=data[-size(levels-1):]
    for n in range(levels,full):
        lw,lh=max(1,w>>n-1),max(1,h>>n-1); nw,nh=max(1,w>>n),max(1,h>>n)
        if edge==4:
            # A level of up to 4x4 is one block. Of a larger one, every other block of every other row is close enough.
            across,down=(lw+3)//4,(lh+3)//4; nx,ny=(nw+3)//4,(nh+3)//4; sx,sy=min(2,across),min(2,down)
            last=b''.join(last[(y*sy*across+x*sx)*unit:][:unit] for y in range(ny) for x in range(nx))
        else:
            sx,sy=lw//nw,lh//nh
            last=bytes(sum(last[((y*sy+j)*lw+x*sx+i)*unit+c] for j in range(sy) for i in range(sx))//(sx*sy) for y in range(nh) for x in range(nw) for c in range(unit))
        data+=last
    return data,full

class TextureSource:
    def __init__(self,archives,cache,own=()):
        self.cache=cache
        self.index={}
        self.made={}        # header: (asset, source, levels left out)
        self.hi={}          # header: (image name, tiled top level) for the map's highmip folder
        self.mine=set()
        for p in [*sorted(archives.glob('*.iwd')),*own]:     # the map's own archives win
            with zipfile.ZipFile(p) as z:
                for name in z.namelist():
                    if name.startswith('images/') and name.endswith('.iwi'):
                        self.index[Path(name).stem.lower()]=(p,name)
                        if p in own: self.mine.add(Path(name).stem.lower())
        exe=helper('TextureEncode')
        self.version=sha(exe.read_bytes())
        self.proc=subprocess.Popen([exe] if exe.suffix!='.dll' else ['dotnet',exe],stdin=subprocess.PIPE,stdout=subprocess.PIPE)

    def sibling(self,name):
        '''Closest real texture of the same role, for images the map author never shipped.'''
        name=name.lower(); tail=name.rpartition('_')[2] if name[-2:-1]=='_' else ''
        best=(0,'')
        for n in self.index:
            if tail and not n.endswith('_'+tail): continue
            k=0
            while k<min(len(n),len(name)) and n[k]==name[k]: k+=1
            best=max(best,(k-abs(len(n)-len(name))/100,n))
        return best[1] if best[0]>=max(8,len(name)*.55) else None

    def own(self,name): return name.lower() in self.mine

    def close(self):
        self.proc.stdin.write(bytes(4))
        self.proc.stdin.close()
        require(self.proc.wait()==0,'texture encoder')

    def trim(self,a,low=False):
        '''Encode a again without its largest level, or None if it has no smaller ones. low allows half the usual
        smallest size, for maps that would not fit the console otherwise.'''
        if a.zone.xenon: return self.stock(a,low)
        _,source,drop=self.made[a.header]
        ld=a.header.child(4)
        if a.header.data[0]==5 or struct.unpack('<BB3HII',ld.data)[6]: return None
        return self.encode(a,source,drop+1,stream=a.header in self.hi,floor=128,low=low)     # still streamed, one level smaller

    def stock(self,a,low=False):
        '''A retail console image without its largest level. Levels follow each other in the pixel data and
        small ones keep their packing, so the rest is the same texture at half the size.'''
        h=self.made.get(a.header) or a.header
        d=h.data; at={r.at:r.target for r in h.refs}
        if struct.unpack_from('>I',d)[0]!=3 or not {4,24,36}<=set(at): return None
        levels,flags,w,hh,depth,fmt,_=struct.unpack('>BB3HII',at[4].data[:16])
        pixels=at[24].data
        if levels<2 or depth!=1 or min(w,hh)<=(128 if d[8]==2 else 64)>>low or pixels is None: return None
        if levels!=max(w,hh).bit_length(): return None
        edge,size={ARGB:(1,4),L8:(1,1),DXT1:(4,8),DXT3:(4,16),DXT5:(4,16),DXN:(4,16)}.get(fmt,(0,0))
        if not edge: return None
        up=lambda n,k: (n+k-1)&-k
        top=up(up(w//edge,32)*up(hh//edge,32)*size,4096)
        w//=2; hh//=2; levels-=1
        n=sum(max(1,(w>>i)//edge)*max(1,(hh>>i)//edge)*size for i in range(levels))
        base,texture,blank=self.run(a,struct.pack('<5I?',n,w,hh,fmt,levels,False),bytes(n))
        if len(blank)!=len(pixels)-top: return None
        desc=Span('GfxImageLoadDef',0,4,1,16,16,struct.pack('>BB3HII',levels,flags,w,hh,1,fmt,0),
                  refs=[Ref(12,Span('D3DTexture',4,4,1,52,52,texture))])
        data=bytearray(40)
        struct.pack_into('>I4xB3xI3HBB',data,0,3,d[8],len(blank),w,hh,1,d[22],1)
        struct.pack_into('<I',data,28,base); data[32:34]=b'\xff\xff'
        e=Span('GfxImage',0,4,1,40,40,data,refs=[Ref(36,at[36]),Ref(24,Span('unsigned char',2,4096,len(blank),1,len(blank),pixels[top:])),Ref(4,desc,insert=True)])
        self.made[a.header]=e
        return e

    def run(self,a,header,linear):
        key=sha(self.version.encode()+header+linear)
        cached=self.cache/key
        if not cached.exists():
            self.proc.stdin.write(header)
            self.proc.stdin.write(linear)
            self.proc.stdin.flush()
            info=self.proc.stdout.read(12)
            base,nt,np=struct.unpack('<III',info)
            body=self.proc.stdout.read(nt+np)
            require(len(body)==nt+np and nt==52,a)
            store(cached,info+body)
        encoded=cached.read_bytes()
        base,nt,np=struct.unpack_from('<III',encoded)
        require(nt==52 and len(encoded)==12+nt+np,a)
        return base,encoded[12:12+nt],encoded[12+nt:]

    def encode(self,a,source=None,drop=0,stream=True,floor=256,low=False):
        b=a.header.data
        semantic=b[11]
        ld=a.header.child(4)
        levels,flags,w,h,depth,fmt,size=struct.unpack('<BB3HII',ld.data)
        require(depth==1,a)
        cube=b[0]==5
        if size:
            linear=ld.child(None).data
            require(len(linear)==size,a)
            fmt={21:ARGB,50:L8}[fmt]
            levels=levels or max(w,h).bit_length()
            flags|=1
        else:
            path,member=self.index[(source or a.name).lower()]
            with zipfile.ZipFile(path) as z:
                w,h,fmt,levels,flags,linear=decode_iwi(z.read(member),semantic)
        linear,levels=complete(linear,w,h,fmt,levels,cube)
        for _ in range(drop):      # the author's own smaller levels, largest first in the data
            if levels==1 and not cube:
                linear=halve(linear,w,h,fmt)
                if linear is None: return None
                w//=2; h//=2; continue
            if levels<2 or min(w,h)<=(128 if semantic==2 else 64)>>low: return None
            edge=1 if fmt in (ARGB,XRGB,L8) else 4     # uncompressed: one pixel per unit, not 4x4 blocks
            top=len(linear); sizes=[max(1,(w>>n)//edge)*max(1,(h>>n)//edge) for n in range(levels)]
            require(top%sum(sizes)==0,(a,w,h,fmt,levels,top))
            linear=linear[top//sum(sizes)*sizes[0]:]; w//=2; h//=2; levels-=1
        self.made[a.header]=(a,source,drop); self.hi.pop(a.header,None)
        # Like retail images and CodXe's own conversions, a large map image keeps its top level in highmip/<name>.hi,
        # read from disk when it is close: the zone, all of which stays in memory, holds the smaller levels only.
        streamed=(stream and not cube and semantic in (2,5,8) and levels>1 and levels==max(w,h).bit_length()
                  and min(w,h)>=floor and len(a.name)+3<=42 and fmt in (ARGB,DXT1,DXT3,DXT5,DXN))
        if streamed:
            edge=1 if fmt==ARGB else 4; sizes=[max(1,(w>>n)//edge)*max(1,(h>>n)//edge) for n in range(levels)]
            unit=len(linear)//sum(sizes); require(unit*sum(sizes)==len(linear),(a,w,h,fmt,levels))
            top=linear[:unit*sizes[0]]
            _,_,tiled=self.run(a,struct.pack('<5I?',len(top),w,h,fmt,1,False),top)
            self.hi[a.header]=(a.name,tiled)
            linear=linear[len(top):]; w//=2; h//=2; levels-=1
        header=struct.pack('<5I?',len(linear),w,h,fmt,levels,cube)
        base,texture,pixels=self.run(a,header,linear); np=len(pixels)
        texture=Span('D3DTexture',4,4,1,52,52,texture)
        pixels=Span('unsigned char',2,4096,np,1,np,pixels)
        desc=Span('GfxImageLoadDef',0,4,1,16,16,struct.pack('>BB3HII',levels,flags,w,h,1,fmt,0),
                  refs=[Ref(12,texture)])
        data=bytearray(40)
        struct.pack_into('>I4xB3xI3HBB',data,0,b[0],semantic,np,w,h,1,b[30],1)
        struct.pack_into('<I',data,28,base)
        if not size: data[32:34]=b'\xff\xff'
        if streamed: data[32:35]=b'\xff\xff\x01'
        return Span('GfxImage',0,4,1,40,40,data,refs=[Ref(36,a.header.child(32)),Ref(24,pixels),Ref(4,desc,insert=True)])
