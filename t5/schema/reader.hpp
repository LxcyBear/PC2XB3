// Freestanding 32-bit layout witness. See build.py for the source files used.
// Receives an unwrapped zone. Reports offsets and field types, never payloads.
#include <stdint.h>
#include <stddef.h>
using u=uint32_t;
using byte=unsigned char;
namespace std {
using ::uint32_t;
using ::int32_t;
using ::uint16_t;
using ::int16_t;
using ::uint8_t;
using ::int8_t;
template<typename T> constexpr bool is_enum_v=__is_enum(T);
template<typename T> using underlying_type_t=__underlying_type(T);
}
namespace endianness {
template<class T> inline T FromBigEndian(T v){
 if constexpr(sizeof(T)==8)return T(__builtin_bswap64(v));
 if constexpr(sizeof(T)==4)return T(__builtin_bswap32(v));
 if constexpr(sizeof(T)==2)return T(__builtin_bswap16(v));
 return v;
}
}
template<int K, class T> struct Asset {static constexpr int EnumEntry=K;using Type=T;};
template<int K, class T> using SubAsset=Asset<K,T>;
template<class A> struct Names;
#define DEFINE_ASSET_NAME_ACCESSOR(A,field) template<> struct Names<A> {static const char* get(const A::Type* p) {return p->field;} }
#define DEFINE_ASSET_NAME_ACCESSOR_SINGLETON(A,text) template<> struct Names<A> {static const char* get(const A::Type*) {return text;} }
#define EXPORT(k) __attribute__((export_name(k)))
extern "C" {
extern byte __heap_base;
void issue(u line,u input,u block,u pos,u a,u b);
void event(u tag,u a,u b,u c,u d,u e,u f);
}
static const byte* source;
static u size,idx,delayed,high,block[7],limit[7],pos[7],peak[7],stack[256],depth,checkpoint[256],active;
static void check(bool valid,u line,u a=0,u b=0) {
 if(!valid){issue(line,idx,active,pos[active],a,b);__builtin_trap();}
}
#define assert(x) check(bool(x),__LINE__)
#define require(x,a,b) check(bool(x),__LINE__,u(a),u(b))
static u read32(const void* ptr) {
 u v;__builtin_memcpy(&v,ptr,4);
 return XENON?__builtin_bswap32(v):v;
}
static u packed(u n,u off){return (n<<29)+off+1;}
static u here(){return packed(active,pos[active]);}
static u loc(const void* a){
 u v=u(a); if(!v)return 0;
 for(u n=0;n<7;n++)if(v>=block[n]&&v<block[n]+limit[n])return packed(n,v-block[n]);
 require(false,v,0);return 0;
}
enum class ZonePointerType { FOLLOWING, INSERT, OFFSET };
static ZonePointerType GetZonePointerType(const void* p){
 return u(p)==0xffffffff?ZonePointerType::FOLLOWING:u(p)==0xfffffffe?ZonePointerType::INSERT:ZonePointerType::OFFSET;
}
template<typename T>struct XAssetInfo;
struct Zone {};
struct ZoneInputStream {
 void PushBlock(u b){
   require(b<7&&depth<256,b,depth);
   stack[depth]=active;checkpoint[depth++]=pos[0];active=b;
   if(!b)event(8,idx,pos[0],0,0,0,0);
 }
 void PopBlock(){
   assert(depth);
   if(!active){pos[0]=checkpoint[depth-1];event(9,idx,pos[0],0,0,0,0);}
   active=stack[--depth];
 }
 static void advance(u b,u n){
   require(n<=limit[b]-pos[b],n,limit[b]);
   pos[b]+=n;
   if(pos[b]>peak[b])peak[b]=pos[b];
 }
 static void alignAt(u b,u alignment){
   require(alignment&&!(alignment&(alignment-1)),alignment,b);
   advance(b,(-pos[b])&(alignment-1));
 }
 template<class T> T* Alloc(u alignment,const void* field,const char* name){
   alignAt(active,alignment);
   event(1,loc(field),here(),alignment,u(name),idx,0);
   return (T*)(block[active]+pos[active]);
 }
 template<class T> T** InsertPointerNative(){
   alignAt(4,4);
   u at=pos[4];
   advance(4,4);
   event(2,packed(4,at),idx,0,0,0,0);
   return (T**)(block[4]+at);
 }
 static void* offset(u value){
   u b=(value-1)>>29,p=(value-1)&0x1fffffff;
   require(b<7&&p<limit[b],value,b<7?limit[b]:0);
   return (void*)(block[b]+p);
 }
 template<class T> T* ConvertOffsetToPointerNative(T* const& value){
   event(3,loc(&value),u(value),idx,0,0,0);
   return (T*)offset(u(value));
 }
 template<class T> T* ConvertOffsetToAliasNative(T* const& value){
   event(4,loc(&value),u(value),idx,0,0,0);
   T** p=(T**)offset(u(value));require(*p!=nullptr,u(value),u(*p));return *p;
 }
 void bytes(void* dest,u n,const char* name,u count,u width){
   u place=here();u at=idx;
   require(u(dest)==block[active]+pos[active],dest,block[active]+pos[active]);
   advance(active,n);
   if(active==2&&XENON){
      at=0x80000000u+delayed;require(n<=size-delayed,n,size);
      delayed+=n;
   }else if(active>=1&&active<=3){at=0xffffffff;}
   else{require(idx<=size&&n<=size-idx,n,size);idx+=n;}
   event(5,place,at,n,u(name),count,width);
   if(at<0x80000000u)__builtin_memcpy(dest,source+at,n);
   else __builtin_memset(dest,0,n);
 }
 template<class T> void Load(T* dst,const char* name,u count=1){
   require(count<=0x30000000/sizeof(T),count,sizeof(T));
   bytes((void*)dst,sizeof(T)*count,name,count,sizeof(T));
 }
 template<class T> void LoadPartial(T* dst,const char* name,u n){bytes(dst,n,name,1,sizeof(T));}
 void str(const char** p){
   if(!*p)return;
   if(u(*p)!=0xffffffff){*p=ConvertOffsetToPointerNative(*p);return;}
   *p=Alloc<const char>(1,p,"XString");
   u end=idx;while(end<size&&source[end])++end;
   require(end<size,end,size);bytes((void*)*p,end-idx+1,"XString",end-idx+1,1);
 }
};
struct AssetLoader {
 Zone& m_zone;ZoneInputStream& m_stream;const char** varXString;u kind;
 AssetLoader(u k,Zone& z,ZoneInputStream& s):m_zone(z),m_stream(s),kind(k){}
 void LoadXString(bool start)const {
   if(start){
     m_stream.Load(varXString,"XString*");
     *varXString=(const char*)read32(varXString);
   }
   m_stream.str(varXString);
 }
 void LoadXStringArray(bool start,u count){
   if(start)m_stream.Load(varXString,"XString*",count);
   for(u i=0;i<count;++i,++varXString){
     if(start)*varXString=(const char*)read32(varXString);
     LoadXString(false);
   }
 }
 template<class A,class T>void finish(T** field){
   u p=loc(field);
   const char* name=Names<A>::get(*field);
   require(name!=nullptr,p,kind);
   event(7,p,kind,u(name),idx,0,0);
   high=(high+15)&~15;
   require(high+sizeof(T)<(__builtin_wasm_memory_size(0)<<16),high,sizeof(T));
   __builtin_memcpy((void*)high,*field,sizeof(T));
   *field=(T*)high;high+=sizeof(T);
 }
};
