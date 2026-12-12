/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetControlVisibility target_0200ea20
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define gBgLayers target_021a0ad0
#define FillTilemapRange target_02008e20
#define InitTextStringBuffer target_0200c034
#define SetMessageArg target_0200c250
#define ExpandTextMarkers target_0200c084
#define FreeTextStringBuffer target_0200c05c
#define SizePromptToText target_020388fc
#define ConfigurePromptActions_02038290 target_02038290
#define SetModeIfChanged target_020176c4
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;typedef MemberCallbackRecord CB;struct Text{int type;u8* buffer;u8 rest[68];};extern "C"{extern u8 gBgLayers[],target_021a5d24[],target_021a5d40[],gMessageBank[];extern CB target_021ecd00[],gNoCallback;void FillTilemapRange(u8*,int),SetControlVisibility(u8*,int),InitTextStringBuffer(Text*),SetMessageArg(Text*,int,u8*),ExpandTextMarkers(Text*,u8*),FreeTextStringBuffer(Text*),SizePromptToText(u8*,u8*,u8*,int,int,int,short,int),ConfigurePromptActions_02038290(u8*,int,CB,CB,CB,CB,CB),SetModeIfChanged(u8*,u8*);u8*GetMessageString(u8*,int);}

extern "C" void ov012_021e5844_usa_OpenCreationNamePrompt_v0(u8*s){FillTilemapRange(gBgLayers,0);SetControlVisibility(s+10388,0);SetControlVisibility(s+39292,0);SetControlVisibility(s+97732,0);SetControlVisibility(s+99052,0);SetControlVisibility(s+12108,0);SetControlVisibility(s+13796,0);SetControlVisibility(s+14748,0);SetControlVisibility(s+15700,0);s[0x2f6c]|=128;Text text;InitTextStringBuffer(&text);target_021a5d24[52]=0;SetMessageArg(&text,11,target_021a5d40);ExpandTextMarkers(&text,GetMessageString(gMessageBank,0xa0000));SizePromptToText(s,s+0x27e4,text.buffer,608,1,11,12,20);CB a;CB b;b=target_021ecd00[83];b.encodedThisAdjustment-=112;a.encodedThisAdjustment=target_021ecd00[85].encodedThisAdjustment-112;a.functionAddress=target_021ecd00[85].functionAddress;ConfigurePromptActions_02038290(s,0,a,b,gNoCallback,gNoCallback,gNoCallback);SetModeIfChanged(s+0x22e4,GetMessageString(gMessageBank,0xb0003));FreeTextStringBuffer(&text);}
