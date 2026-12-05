struct Locks {int words[8];};typedef unsigned char u8;typedef void (*Signal)(int);extern "C" u8 target_021dde70[],target_021d4680[],target_021ddd80[],target_021ddda4[];extern "C" Signal target_021de1a4[];extern "C" int target_02093d00(void*);extern "C" void target_02093be4(void*),target_02093c68(void*),target_020a79c8(int);

static inline int increment(int *base){return ++base[7];} static inline int decrement(int *base){return --base[7];}
extern "C" int main_020ab2dc_usa_RaiseSignal(int signal){
 if(signal<1 || signal>7)return -1;
 if(!target_02093d00(target_021dde70)){*(int *)(target_021ddd80+0x1c)=*(int *)(*(u8 **)(target_021d4680+4)+0x6c);*(int *)(target_021ddda4+0x1c)=1;}
 else if(*(int *)(target_021ddd80+0x1c)==*(int *)(*(u8 **)(target_021d4680+4)+0x6c)){increment((int *)target_021ddda4);}
 else{target_02093be4(target_021dde70);*(int *)(target_021ddd80+0x1c)=*(int *)(*(u8 **)(target_021d4680+4)+0x6c);*(int *)(target_021ddda4+0x1c)=1;}
 Signal handler=target_021de1a4[signal-1];
 if(handler!=(Signal)1)target_021de1a4[signal-1]=0;
 if(decrement((int *)target_021ddda4)==0)target_02093c68(target_021dde70);
 if(handler==(Signal)1 || (!handler && signal==1))return 0;
 if(!handler)target_020a79c8(0);
 handler(signal);return 0;
}
