#include "src/guided_codegen/usa/prompt_positions.h"
extern "C"{extern MemberCallbackRecord target_021e1b80[];void target_02005ba4(u8*,int);}
extern "C"{extern u8 target_020c97d8[];unsigned short* target_020059b4(u8*);}
extern "C"{void target_02011960(u8*,int,int),target_02005bb0(u8*,int),target_0200f084(u8*,short,short,int,unsigned char);extern u8 target_021a5855[],target_021a58d5[];}
struct G24{u8 pad[0xb08];u8 flag;};extern "C" G24 target_021cad24;
extern "C" u8 target_021a2d24[];

extern "C" void ov009_021df65c_usa_SelectTouchedListEntry_v0(u8* s,u8* button){int y=target_020059b4(target_020c97d8)[1];if(y<14||y>146)return;int index=button[188]-80;index+=((*(int*)(s+0x11264))/171)*9;if(index==(*(int*)(s+0x1125c))||index>=(*(int*)(s+0x11258)))return;volatile u8* states=target_021a58d5;(s+(target_021a2d24+0x2b31)[(*(int*)(s+0x1125c))])[0x3b68]=0;(*(int*)(s+0x1125c))=index;(*(int*)(s+0x11260))=(target_021a2d24+0x2b31)[index];if(!states[(*(int*)(s+0x11260))])return;target_02005ba4(s+0x120,14);target_0200f084(s+0xcfa0,120,*(short*)(button+22)-(*(short*)(s+0xcede)-*(short*)(s+0x3e46)),8,4);if(states[(*(int*)(s+0x11260))]==1){states[(*(int*)(s+0x11260))]=2;target_021cad24.flag=1;}(*(int*)(s+0x11248))=4;(*(int*)(s+0x112b0))=8;(*(int*)(s+0x112ac))=(*(int*)(s+0x112a4));(*(int*)(s+0x112a8))=160;}
