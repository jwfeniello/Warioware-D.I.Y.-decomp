/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RaiseSignal main_020ab2dc_usa_RaiseSignal
#define RaiseSignal_bss_021de1a4 target_021de1a4
#define RaiseSignal_bss_021dde70 target_021dde70
#define OSi_ThreadInfo target_021d4680
#define OS_TryLockMutex target_02093d00
#define OS_LockMutex target_02093be4
#define OS_UnlockMutex target_02093c68
#define RunExitHandlersThenExit target_020a79c8
/* NAMES END */
#pragma optimize_for_size off
typedef unsigned char u8;typedef void (*Signal)(int);
struct Mutex {int words[6];};
extern "C" Mutex RaiseSignal_bss_021dde70[];
#define MX(r) ((Mutex *)RaiseSignal_bss_021dde70)
extern "C" int target_021ddd80[],target_021ddda4[];extern "C" u8 OSi_ThreadInfo[];
extern "C" Signal RaiseSignal_bss_021de1a4[];extern "C" int OS_TryLockMutex(void*);extern "C" void OS_LockMutex(void*),OS_UnlockMutex(void*),RunExitHandlersThenExit(int);
#pragma always_inline on
#define CUR (*(int *)(*(u8 **)(OSi_ThreadInfo+4)+0x6c))
static inline int Cur(){return CUR;}
static inline void begin_region(int r){
 if(!OS_TryLockMutex(MX(r))){target_021ddd80[r]=CUR;target_021ddda4[r]=1;}
 else if(target_021ddd80[r]==Cur()){target_021ddda4[r]++;}
 else{OS_LockMutex(MX(r));target_021ddd80[r]=CUR;target_021ddda4[r]=1;}
}
static inline void end_region(int r){
 if(--target_021ddda4[r]==0)OS_UnlockMutex(MX(r));
}
extern "C" int RaiseSignal(int signal){
 if(signal<1 || signal>7)return -1;
 begin_region(7);
 Signal handler=RaiseSignal_bss_021de1a4[signal-1];
 if(handler!=(Signal)1)RaiseSignal_bss_021de1a4[signal-1]=0;
 end_region(7);
 if(handler==(Signal)1 || (!handler && signal==1))return 0;
 if(!handler)RunExitHandlersThenExit(0);
 handler(signal);return 0;
}
