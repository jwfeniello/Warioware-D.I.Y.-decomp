/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishProfileMenu ov006_021e0ce4_usa_FinishProfileMenu_v0
#define gSaveManagerHigh target_021cad24
#define gSaveManager target_021a2d24
#define CommitSaveWithWorkerSync target_0202c25c
#define RequestSceneMode target_02002298
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
#define SetSoundModeBySetting target_020060b8
#define StopSoundStreamIfActive target_020183dc
#define CallResetPitchDetector target_02017b9c
#define OpenSceneActionPrompt_021e0b70 target_021e0b70
#define SetEntryAnimation target_02011960
#define SetMenuMessageTextExpanded target_02043ae4
#define SetControlVisibility target_0200ea20
#define MoveSpriteToObjectPos target_0200f144
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C"{extern MemberCallbackRecord target_021e17a0[];extern u8 target_020ca010[],target_021a2d5f[],target_021a2d4c[];struct S4{u8 pad[0xb24];u8 state;};extern S4 target_021a4d24;void ShowControlWithParams(u8*,int,int,int,int),SetSoundModeBySetting(u8*,int),StopSoundStreamIfActive(u8*),CallResetPitchDetector(u8*);}
extern "C"{extern u8 gSaveManager[],gSaveManagerHigh[];extern int target_021a5850;void CommitSaveWithWorkerSync(u8*),OpenSceneActionPrompt_021e0b70(u8*,u8*),SetEntryAnimation(u8*,int,int),SetMenuMessageTextExpanded(u8*,int),SetControlVisibility(u8*,int),MoveSpriteToObjectPos(u8*,u8*,int,int);}
extern "C"{void RequestSceneMode(u8*,int),ResetMenuSoundState(u8*,int);}
#pragma always_inline on
static inline void markChanged(signed char flag){gSaveManagerHigh[0xb08]=flag;if(gSaveManagerHigh[0xb08])CommitSaveWithWorkerSync(gSaveManager);}

extern "C" void FinishProfileMenu(u8* s){if(target_021a4d24.state==1){target_021a4d24.state=2;markChanged(1);}RequestSceneMode(*(u8**)(s+16),32);ResetMenuSoundState(target_020ca010,16);}
