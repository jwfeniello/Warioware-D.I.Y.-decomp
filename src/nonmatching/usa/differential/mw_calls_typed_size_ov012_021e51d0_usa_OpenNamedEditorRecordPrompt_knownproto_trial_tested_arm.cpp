/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetControlVisibility target_0200ea20
#define SetMessageArg target_0200c250
#define gBgLayers target_021a0ad0
#define FillTilemapRange target_02008e20
#define InitTextStringBuffer target_0200c034
#define ExpandTextMarkers target_0200c084
#define FreeTextStringBuffer target_0200c05c
#define GetObjectName target_02030f94
#define OpenObjectFrameCopyPrompt_02038b48 target_02038b48
#define SetModeIfChanged target_020176c4
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ConfigurePromptActions_02038290 target_02038290
#define gNoCallback target_020bfc00
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
struct PromptText{int state,message;u8 storage[68];};extern "C"{extern MemberCallbackRecord target_021ecd00[];extern u8 gBgLayers[],target_021a5d24[],target_021a5d40[];void FillTilemapRange(u8*,unsigned short),SetControlVisibility(u8*,int),InitTextStringBuffer(PromptText*),SetMessageArg(PromptText*,int,u8*),ExpandTextMarkers(PromptText*,int),SetModeIfChanged(u8*,int),FreeTextStringBuffer(PromptText*);}
extern "C"{u8* GetObjectName(u8*,int);void OpenObjectFrameCopyPrompt_02038b48(u8*,int,u8*,int);}

extern "C" void ov012_021e51d0_usa_OpenNamedEditorRecordPrompt_v0(u8* scene){scene[0x58]&=127;FillTilemapRange(gBgLayers,0);SetControlVisibility(scene+0x47a4,0);SetControlVisibility(scene+0x63cc,0);int slot=scene[0x5ec8];PromptText text;InitTextStringBuffer(&text);target_021a5d24[0x34]=0;SetMessageArg(&text,11,target_021a5d40);SetMessageArg(&text,2,GetObjectName(target_021a5d24,slot));ExpandTextMarkers(&text,GetMessageString(gMessageBank,0xa0001));OpenObjectFrameCopyPrompt_02038b48(scene,text.message,scene+0x27e4,608);MemberCallbackRecord cb40,cb99,cb97,cb41;cb41=target_021ecd00[41];cb41.encodedThisAdjustment-=112;cb40=target_021ecd00[40];cb40.encodedThisAdjustment-=112;cb97=target_021ecd00[97];cb97.encodedThisAdjustment-=112;cb99=target_021ecd00[99];cb99.encodedThisAdjustment-=112;ConfigurePromptActions_02038290(scene,0,cb99,cb97,cb41,cb40,gNoCallback);FreeTextStringBuffer(&text);}
