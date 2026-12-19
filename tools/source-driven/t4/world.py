"""T4 single-player world codecs. Input addresses are rebound by Writer."""
import struct
from dataclasses import replace
from .graph import Asset, Ref, Span, RUNTIME, require

def swap(data, pattern='w'):
    # Each letter is a four-byte group. h=two halves, l/t=one half, b=bytes.
    b=bytearray(data)
    if pattern=='u16':
        require(len(b)%2==0,'odd halfword buffer')
        b[::2],b[1::2]=b[1::2],b[::2]
        return b
    require(len(b)%(4*len(pattern))==0,(len(b),pattern))
    for i in range(0,len(b),4):
        ch=pattern[(i//4)%len(pattern)]
        if ch=='w': b[i:i+4]=b[i:i+4][::-1]
        if ch in 'hl': b[i:i+2]=b[i:i+2][::-1]
        if ch in 'ht': b[i+2:i+4]=b[i+2:i+4][::-1]
    return b

def records(data, width):
    require(len(data)%width==0,'truncated record')
    for i in range(0,len(data),width):
        yield data[i:i+width]

def u16(b,i): return struct.unpack_from('<H',b,i)[0]
def u32(b,i): return struct.unpack_from('<I',b,i)[0]
def put(b,i,n): struct.pack_into('>I',b,i,n)
def packed_axis(b):
    xyz=struct.unpack('<fff',b)
    require(abs(sum(x*x for x in xyz)-1)<0.002,'non-unit model axis')
    return sum((round(max(-1,min(1,x))*511)&1023)<<(10*k) for k,x in enumerate(xyz))

LAYOUT={
    'ComWorld':'w','ComPrimaryLight':'bl'+'w'*16,'ComBurnableCell':'w',
    'GfxLight':'t'+'w'*15,'GfxReflectionProbe':'w','cplane_s':'wwwwb',
    'GfxCell':'w'*12+'bw','GfxAabbTree':'wwwwwwhhww','GfxLightmapArray':'w',
    'GfxLightGridEntry':'l','GfxBrushModel':'w','MaterialMemory':'w',
    'GfxWorldVertex':'w','GfxShadowGeometry':'hww','GfxLightRegion':'w',
    'GfxStaticModelInst':'w','GameWorldSp':'w','pathlink_s':'wlb',
    'pathnode_tree_t':'w','std::uint16_t':'u16','LeafBrush':'u16',
    'dmaterial_t':'b'*16+'ww','cbrushside_t':'wwl','cNode_t':'wh',
    'cLeaf_t':'hwwwwwwwwwl','vec3_t':'w','cmodel_t':'w'*7+'hwwwwwwwwwl',
    'cbrush_t':'wwwwwwwwwhhhwhhhbbww','cStaticModel_s':'w',
    'MapEnts':'w','RawFile':'w','LocalizeEntry':'w',
    'DynEntityDef':'w'*9+'hwwwb'+'w'*6+'l',
    'MaterialTextureDef':'wbbw','MaterialConstantDef':'wbbbwwww','GfxStateBits':'w'
}
BYTES={'XString','const char','char','GfxLightGridColors','ComBurnableSample','cbrushedge_t'}
