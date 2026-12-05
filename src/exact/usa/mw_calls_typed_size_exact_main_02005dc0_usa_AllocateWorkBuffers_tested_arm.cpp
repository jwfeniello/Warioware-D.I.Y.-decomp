struct WorkBuffers {
 char pad0[0xd4000];void* blocks[2];char pad1[0x102c];void* buffers[2];
};
extern "C" {void target_02005e68(WorkBuffers*);void* target_02002730(unsigned,int);void* target_0208db34(void*,unsigned);}

extern "C" int main_02005dc0_usa_AllocateWorkBuffers(WorkBuffers* w){if(w->buffers[0] && w->buffers[1])return 1;target_02005e68(w);for(int i=0;i<2;++i){w->blocks[i]=target_02002730(0x19000,0);if(w->blocks[i]) w->buffers[i]=target_0208db34(w->blocks[i],0x19000);}if(w->buffers[0] && w->buffers[1])return 1;target_02005e68(w);return 0;}