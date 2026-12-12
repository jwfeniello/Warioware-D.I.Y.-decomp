/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateButtonAndPlaySound target_02037bd4
#define ResetMenuSoundState target_02005f8c
#define PlaySoundEffectAlt target_02005bb0
#define StartScreenFadeOnce target_02005f30
#define PlaySoundEffect target_02005ba4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define ShowControlWithParams target_02012198
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;extern "C"{extern u8 target_021cad24[],target_020ca010[],target_021a33da[],target_0219f010[];extern unsigned target_021a5850;extern int target_021a2c34,target_021a2bb4;extern short target_020c0b5c,target_021a2b78;extern MemberCallbackRecord target_021e5540[];void ActivateButtonAndPlaySound(u8*,u8*,int,int,int),ResetMenuSoundState(u8*,int),PlaySoundEffectAlt(u8*,int),StartScreenFadeOnce(u8*,int),PlaySoundEffect(u8*,short),MoveWidgetToAbsolutePositionAlt(u8*,int,int,int,int),ShowControlWithParams(u8*,int,int,int,int);}
struct Options{unsigned bit:1,mute:1,rest:30;};

extern "C" void ov008_021e0238_usa_ToggleRecordMenuMusic_v0(u8*s,u8*b){unsigned*setting=&target_021a5850;bool mute=!(*setting&2);ActivateButtonAndPlaySound(s,b,0,mute?3:2,0);if(mute!=((*setting&2)!=0)){target_021cad24[0xb08]=1;unsigned opts=target_021a5850;opts&=~2;opts|=mute<<1;target_021a5850=opts;}if(*setting&2){ResetMenuSoundState(target_020ca010,16);PlaySoundEffectAlt(s+0x2265c,0);}else{StartScreenFadeOnce(target_020ca010,336);PlaySoundEffect(s+0x2265c,313);}}
