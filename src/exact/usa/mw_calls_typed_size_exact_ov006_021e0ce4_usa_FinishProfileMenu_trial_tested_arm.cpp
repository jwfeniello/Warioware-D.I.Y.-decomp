#include "src/guided_codegen/usa/prompt_positions.h"
extern "C"{extern MemberCallbackRecord target_021e17a0[];extern u8 target_020ca010[],target_021a2d5f[],target_021a2d4c[];struct S4{u8 pad[0xb24];u8 state;};extern S4 target_021a4d24;void target_02012198(u8*,int,int,int,int),target_020060b8(u8*,int),target_020183dc(u8*),target_02017b9c(u8*);}
extern "C"{extern u8 target_021a2d24[],target_021cad24[];extern int target_021a5850;void target_0202c25c(u8*),target_021e0b70(u8*,u8*),target_02011960(u8*,int,int),target_02043ae4(u8*,int),target_0200ea20(u8*,int),target_0200f144(u8*,u8*,int,int);}
extern "C"{void target_02002298(u8*,int),target_02005f8c(u8*,int);}
#pragma always_inline on
static inline void markChanged(signed char flag){target_021cad24[0xb08]=flag;if(target_021cad24[0xb08])target_0202c25c(target_021a2d24);}

extern "C" void ov006_021e0ce4_usa_FinishProfileMenu_v0(u8* s){if(target_021a4d24.state==1){target_021a4d24.state=2;markChanged(1);}target_02002298(*(u8**)(s+16),32);target_02005f8c(target_020ca010,16);}
