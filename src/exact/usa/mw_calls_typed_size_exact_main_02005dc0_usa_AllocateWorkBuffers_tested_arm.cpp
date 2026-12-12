/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AllocateWorkBuffers main_02005dc0_usa_AllocateWorkBuffers
#define FreeSoundDataBuffers target_02005e68
#define AllocWithFlags target_02002730
#define CreateHeapInRegion target_0208db34
/* NAMES END */
struct WorkBuffers {
 char pad0[0xd4000];void* blocks[2];char pad1[0x102c];void* buffers[2];
};
extern "C" {void FreeSoundDataBuffers(WorkBuffers*);void* AllocWithFlags(unsigned,int);void* CreateHeapInRegion(void*,unsigned);}

extern "C" int AllocateWorkBuffers(WorkBuffers* w){if(w->buffers[0] && w->buffers[1])return 1;FreeSoundDataBuffers(w);for(int i=0;i<2;++i){w->blocks[i]=AllocWithFlags(0x19000,0);if(w->blocks[i]) w->buffers[i]=CreateHeapInRegion(w->blocks[i],0x19000);}if(w->buffers[0] && w->buffers[1])return 1;FreeSoundDataBuffers(w);return 0;}