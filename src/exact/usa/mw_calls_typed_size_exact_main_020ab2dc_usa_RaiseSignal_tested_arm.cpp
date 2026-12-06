#pragma optimize_for_size off
typedef unsigned char u8;typedef void (*Signal)(int);
struct Mutex {int words[6];};
extern "C" Mutex target_021dde70[];
#define MX(r) ((Mutex *)target_021dde70)
extern "C" int target_021ddd80[],target_021ddda4[];extern "C" u8 target_021d4680[];
extern "C" Signal target_021de1a4[];extern "C" int target_02093d00(void*);extern "C" void target_02093be4(void*),target_02093c68(void*),target_020a79c8(int);
#pragma always_inline on
#define CUR (*(int *)(*(u8 **)(target_021d4680+4)+0x6c))
static inline int Cur(){return CUR;}
static inline void begin_region(int r){
 if(!target_02093d00(MX(r))){target_021ddd80[r]=CUR;target_021ddda4[r]=1;}
 else if(target_021ddd80[r]==Cur()){target_021ddda4[r]++;}
 else{target_02093be4(MX(r));target_021ddd80[r]=CUR;target_021ddda4[r]=1;}
}
static inline void end_region(int r){
 if(--target_021ddda4[r]==0)target_02093c68(MX(r));
}
extern "C" int main_020ab2dc_usa_RaiseSignal(int signal){
 if(signal<1 || signal>7)return -1;
 begin_region(7);
 Signal handler=target_021de1a4[signal-1];
 if(handler!=(Signal)1)target_021de1a4[signal-1]=0;
 end_region(7);
 if(handler==(Signal)1 || (!handler && signal==1))return 0;
 if(!handler)target_020a79c8(0);
 handler(signal);return 0;
}
