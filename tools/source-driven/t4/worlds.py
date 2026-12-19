"""Single-player world assets: render world, collision, path nodes and entities."""
import math, struct
from dataclasses import replace
from .convert import Encoder, vertices
from .fields import convert, plan
from .graph import Ref, Span, require
from .world import swap, records, packed_axis, u16, u32, put, LAYOUT

# Padding and packed bytes that the structure dump types as plain integers.
PATTERN=('GfxLight','GfxReflectionProbe','cplane_s','GfxCell','GfxAabbTree','GfxLightmapArray','GfxLightGridEntry',
         'GfxBrushModel','MaterialMemory','GfxShadowGeometry','GfxLightRegion','GfxStaticModelInst','pathlink_s','pathnode_tree_t')

class WorldEncoder(Encoder):
    """usable(model) decides whether a static or collision model can be drawn at all."""
    def __init__(self,scripts,pc,usable=lambda a:True):
        super().__init__(scripts)
        self.world=pc
        self.dropped=set()
        self.gfx=next(a for a in pc.assets if a.kind==18)
        self.clip=next(a for a in pc.assets if a.kind in (12,13))
        self.static(usable)
        self.render()
        self.collision(usable)

    def static(self,usable):
        g=self.gfx.header
        self.count=0
        refs=self.at(g)
        if 688 not in refs: return
        draws=refs[688].target; inst=refs[676].target
        index={}; out=bytearray(); links=[]; models=self.at(draws)
        for i,row in enumerate(records(draws.data,92)):
            model=models[92*i+56].target
            if not usable(model):
                self.dropped.add(model.name); continue
            index[i]=len(index)
            links.append(Ref(len(out)+32,model,packed=models[92*i+56].packed))
            out+=swap(row[:16])
            for axis in records(row[16:52],12): out+=struct.pack('>I',packed_axis(axis))
            out+=swap(row[52:60])+bytes(2)+row[70:73]+bytes(19)
        require(index,'no usable static models')
        self.count=len(index)
        self.overrides[draws]=replace(draws,data=out,size=len(out),width=60,count=len(index),refs=links)
        data=b''.join(swap(inst.data[28*i:28*i+28]) for i in index)
        self.overrides[inst]=replace(inst,data=data,size=len(data),count=len(index))
        for s in self.gfx.spans:
            if s.typ not in ('GfxAabbTree','GfxShadowGeometry'): continue
            tree=s.typ=='GfxAabbTree'
            buf=swap(s.data,LAYOUT[s.typ]); links=[]
            for r in s.refs:
                if not tree and r.at%12!=8:
                    links.append(r); continue
                at=r.at-(2 if tree else 6); n=u16(s.data,at)
                source=r.target.data[r.delta:r.delta+2*n]
                require(len(source)==2*n,'static model index list')
                ids=[index[i] for i, in struct.iter_unpack('<H',source) if i in index]
                struct.pack_into('>H',buf,at,len(ids))
                if not ids:
                    put(buf,r.at,0); continue
                new=struct.pack(f'>{len(ids)}H',*ids)
                links.append(Ref(r.at,Span('unsigned short',4,2,len(ids),2,len(new),new)))
            self.overrides[s]=replace(s,data=buf,refs=links)

    @staticmethod
    def at(s): return {r.at:r for r in s.refs}

    def render(self):
        s=self.gfx.header; b=s.data
        a,w,ops,ptr=plan('GfxWorld')
        require(len(b)==a==800 and w==900,'GfxWorld size')
        require(not u32(b,28),'PC streaming info')
        d=convert('GfxWorld',b)
        d[88]=b[44]
        put(d,704,self.count)
        refs=[]
        for r in s.refs:
            q={56:100,68:140}.get(r.at) or ptr[r.at]
            if 644<=r.at<=664:
                n=4*u32(b,636 if r.at<656 else 640)
                self.overrides[r.target]=replace(r.target,align=128,count=n,size=n)
            refs.append(replace(r,at=q))
        # sceneEntCellBits: 0x100 words per cell on PC, 0x200 on the console.
        c=self.at(s)[276].target
        require(c.typ=='unsigned int' and c.count==256*u32(b,264),'cell bits')
        self.overrides[c]=replace(c,count=2*c.count,size=2*c.size)
        layer=self.at(s).get(68)
        if layer: self.layer=layer.target
        else: self.layer=None
        rows=self.at(s).get(332)        # light grid rows: four halves and a word before the bytes
        if rows:
            starts=self.at(s)[324].target.data; rows=rows.target; d2=bytearray(rows.data)
            for o in {o for o, in struct.iter_unpack('<H',starts)}-{0xffff}:
                d2[4*o:4*o+12]=swap(rows.data[4*o:4*o+12],'hhw')
            self.overrides[rows]=replace(rows,data=d2)
        self.overrides[s]=replace(s,width=900,size=900,data=d,refs=refs)

    def collision(self,usable):
        s=self.clip.header; b=s.data
        # The client count includes 256 spare slots that the game spawns debris and
        # grenades into, so they must be allocated even without dynamic entities.
        require(u16(b,262)>=u16(b,260)+256,('spare dynamic entity slots',u16(b,260),u16(b,262)))
        sm=self.at(s).get(20)
        if not sm: return
        sm=sm.target; packed=bytearray(); links=[]; models=self.at(sm); keep=0
        for i,row in enumerate(records(sm.data,80)):
            r=models[i*80+4]
            if usable(r.target):
                links.append(Ref(len(packed)+4,r.target,packed=r.packed)); packed+=swap(row); keep+=1
        if keep==sm.count: return
        require(keep,'no usable collision models')
        e=super().pc(s); d=bytearray(e.data); put(d,16,keep)
        self.overrides[sm]=replace(sm,data=packed,refs=links,count=keep,size=len(packed))
        self.overrides[s]=replace(e,data=d)

    def pc(self,s):
        t,b=s.typ,s.data
        if s.owner.kind in (12,13,14,15,17,18) and b is not None:
            if t=='GfxWorldVertex': return replace(s,data=vertices(b,44,(36,40)))
            if s is self.layer: return replace(s,data=swap(b))
            if t=='cLeafBrushNode_s':
                d=bytearray()
                for row in records(b,20):
                    leaf=struct.unpack_from('<h',row,2)[0]>0
                    d+=swap(row,'twwbb' if leaf else 'twwwh')
                return replace(s,data=d)
            if t=='GfxSurface':
                d=bytearray()
                for row in records(b,52):
                    bounds=swap(row[28:])
                    d+=swap(row[:16],'wwhw')+bounds+swap(row[16:24])+row[24:28]+bounds
                return replace(s,width=76,size=len(d),data=d,refs=[replace(r,at=r.at//52*76+44) for r in s.refs])
            if t in PATTERN: return replace(s,data=swap(b,LAYOUT[t]))
        return super().pc(s)

    def stream(self,streamed):
        """Texture streaming lists: which surfaces and static models want full size images, and from where.
        streamed(material or model) tells whether it shows an image with a separate top mip."""
        g=self.gfx.header; at=self.at(g); e=self.overrides[g]
        s=at[680].target; srefs=self.at(s); vb=at[56].target.data; ib=at[20].target.data
        require(s.typ=='GfxSurface',s)
        new=bytearray(); items=[]
        never=struct.pack('>6f',*[131072.]*3,*[-131072.]*3)
        for i,row in enumerate(records(s.data,52)):
            first,vc,tc,base=struct.unpack_from('<IHHI',row,4); box=struct.unpack_from('<6f',row,28); top=never
            if streamed(srefs[52*i+20].target):
                area=uv=0.
                for k in range(tc):
                    v=[44*(first+x) for x in struct.unpack_from('<3H',ib,2*(base+3*k))]
                    a,b,c=(struct.unpack_from('<3f',vb,o) for o in v); p,q,r=(struct.unpack_from('<2f',vb,o+20) for o in v)
                    d=[b[j]-a[j] for j in range(3)]; f=[c[j]-a[j] for j in range(3)]
                    area+=math.sqrt((d[1]*f[2]-d[2]*f[1])**2+(d[2]*f[0]-d[0]*f[2])**2+(d[0]*f[1]-d[1]*f[0])**2)
                    uv+=abs((q[0]-p[0])*(r[1]-p[1])-(q[1]-p[1])*(r[0]-p[0]))
                if uv>0 and area>0:
                    reach=min(3.77*math.sqrt(area/uv),4096.)
                    b=[*(x-reach for x in box[:3]),*(x+reach for x in box[3:])]
                    top=struct.pack('>6f',*b); items.append((b,i))
            new+=swap(row[:16],'wwhw')+top+swap(row[16:24])+row[24:28]+swap(row[28:])
        self.overrides[s]=replace(s,width=76,size=len(new),data=new,refs=[replace(r,at=r.at//52*76+44) for r in s.refs])
        if 688 in at:
            draws=self.overrides[at[688].target]; inst=self.overrides[at[676].target].data
            for r in draws.refs:
                i=r.at//60
                if streamed(r.target):
                    b=struct.unpack_from('>6f',inst,28*i)
                    items.append(([*(x-270 for x in b[:3]),*(x+270 for x in b[3:])],~i&0xffffffff))
        require(len(items)<65536,'streaming list size')
        if not items: return
        def split(part):
            if len(part)<=96: return [part]
            mid=lambda ax:lambda it:it[0][ax]+it[0][ax+3]
            spread=lambda ax:max(map(mid(ax),part))-min(map(mid(ax),part))
            at=mid(max(range(3),key=spread)); part.sort(key=lambda it:(at(it),it[1])); h=len(part)//2
            return [part[:h],part[h:]]
        queue=[items]; done=0; leaves=[]
        # Breadth first: children are contiguous. Item ranges are assigned depth first afterwards.
        tree=[]
        while done<len(queue):
            kids=split(queue[done]); first=len(queue)
            tree.append((first,len(kids) if len(kids)>1 else 0))
            if len(kids)>1: queue+=kids
            done+=1
        span=[None]*len(tree)
        def place(n):
            start=len(leaves); first,count=tree[n]
            if count:
                for k in range(first,first+count): place(k)
            else: leaves.extend(it[1] for it in queue[n])
            span[n]=(start,len(leaves)-start)
        place(0)
        out=bytearray()
        for (first,count),(start,total),part in zip(tree,span,queue):
            lo=[min(it[0][k] for it in part) for k in range(3)]; hi=[max(it[0][k] for it in part) for k in range(3,6)]
            out+=struct.pack('>4H6f',start,total,first,count,*lo,*hi)
        d=bytearray(e.data); put(d,60,len(tree)); put(d,68,len(leaves))
        refs=list(e.refs); j=next(i for i,r in enumerate(refs) if r.at>72)
        refs[j:j]=[Ref(64,Span('GfxStreamingAabbTree',4,4,len(tree),32,len(out),out)),
                   Ref(72,Span('int',4,4,len(leaves),4,4*len(leaves),struct.pack(f'>{len(leaves)}I',*leaves)))]
        self.overrides[g]=replace(e,data=d,refs=refs)
        self.streams=(len(tree),len(leaves))
