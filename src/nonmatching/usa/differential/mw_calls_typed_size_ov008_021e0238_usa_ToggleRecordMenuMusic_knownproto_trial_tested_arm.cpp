/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleMakerMaticMusic ov008_021e0238_usa_ToggleRecordMenuMusic_v0
#define gSaveFlags target_021a5850
#define gSaveManagerHigh target_021cad24
#define ActivateButtonAndPlaySound target_02037bd4
#define ResetMenuSoundState target_02005f8c
#define PlaySoundEffectAlt target_02005bb0
#define StartScreenFadeOnce target_02005f30
#define PlaySoundEffect target_02005ba4
#define gMakerMaticKind target_021a2c34
#define gGraphicsColorPage target_021a2bb4
#define gGraphicsLastTool target_020c0b5c
#define gGraphicsEditColor target_021a2b78
#define gMakerMaticCallbacks target_021e5540
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define ShowControlWithParams target_02012198
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;extern "C"{extern u8 gSaveManagerHigh[],target_020ca010[],target_021a33da[],target_0219f010[];extern unsigned gSaveFlags;extern int gMakerMaticKind,gGraphicsColorPage;extern short gGraphicsLastTool,gGraphicsEditColor;extern MemberCallbackRecord gMakerMaticCallbacks[];void ActivateButtonAndPlaySound(u8*,u8*,int,int,int),ResetMenuSoundState(u8*,int),PlaySoundEffectAlt(u8*,int),StartScreenFadeOnce(u8*,int),PlaySoundEffect(u8*,short),MoveWidgetToAbsolutePositionAlt(u8*,int,int,int,int),ShowControlWithParams(u8*,int,int,int,int);}

extern "C" void ToggleMakerMaticMusic(u8*s,u8*b){unsigned*setting=&gSaveFlags;bool mute=!(*setting&2);ActivateButtonAndPlaySound(s,b,0,mute?3:2,0);if(mute!=((*setting&2)!=0)){gSaveManagerHigh[0xb08]=1;unsigned opts=gSaveFlags;opts&=~2;opts|=mute<<1;gSaveFlags=opts;}if(*setting&2){ResetMenuSoundState(target_020ca010,16);PlaySoundEffectAlt(s+0x2265c,0);}else{StartScreenFadeOnce(target_020ca010,336);PlaySoundEffect(s+0x2265c,313);}}
