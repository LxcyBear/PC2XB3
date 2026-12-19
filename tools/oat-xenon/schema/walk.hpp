extern "C" EXPORT("base") u heap(){ return u(&__heap_base); }
extern "C" EXPORT("walk") u walk(u len){
 source=&__heap_base;
 size=len;
 idx=36;
 high=(heap()+len+255)&~255;
 delayed=36+read32(source);
 require(delayed<=size,delayed,size);
 for(u i=0;i<7;++i){
   limit[i]=read32(source+8+i*4);
   block[i]=high;
   require(limit[i]<0x20000000,limit[i],i);
   high+=((limit[i]+255)&~255)+256;
   require(high<(__builtin_wasm_memory_size(0)<<16),high,i);
 }
 Zone z;
 ZoneInputStream stream;
 stream.PushBlock(4);
 u sc=read32(source+idx),ac=read32(source+idx+8);
 require(ac<200000&&sc<65536,sc,ac);
 idx+=16;
 event(0,sc,ac,delayed,size,0,0);
 delayed=0;
 if(sc) {
   const char** p=stream.Alloc<const char*>(4,nullptr,"ScriptStringList");
   AssetLoader loader(0,z,stream);loader.varXString=p;
   loader.LoadXStringArray(true,sc);
 }
 XAsset* a=stream.Alloc<XAsset>(4,nullptr,"XAsset");
 stream.Load<XAsset>(a,"XAsset",ac);
 for(u i=0;i<ac;++i,++a){
   a->type=XAssetType(read32(&a->type));a->header.data=(void*)read32(&a->header.data);
   event(10,i,a->type,loc(&a->header.data),idx,0,0);
   switch(a->type){
    //DISPATCH
    default: require(false,i,a->type);
   }
   require(depth==1&&active==4,depth,active);
 }
 stream.PopBlock();
 for(u n=0;n<7;n++)event(11,n,pos[n],peak[n],limit[n],0,0);
 event(12,idx,delayed,high,0,0,0);
 return idx;
}
