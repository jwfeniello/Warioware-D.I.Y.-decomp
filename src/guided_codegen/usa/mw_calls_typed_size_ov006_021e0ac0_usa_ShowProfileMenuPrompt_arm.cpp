/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowProfileMenuPrompt ov006_021e0ac0_usa_ShowProfileMenuPrompt
#define OpenSceneActionPrompt_021e0b70 target_021e0b70
#define gNoCallback target_020bfc00
#define ShowControlWithParams target_02012198
#define SetSoundModeBySetting target_020060b8
#define StopSoundStreamIfActive target_020183dc
#define CallResetPitchDetector target_02017b9c
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define CommitSaveWithWorkerSync target_0202c25c
#define SetEntryAnimation target_02011960
#define SetMenuMessageTextExpanded target_02043ae4
#define SetControlVisibility target_0200ea20
#define MoveSpriteToObjectPos target_0200f144
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define SizePromptToText target_020388fc
#define ConfigurePromptWindow_02038514 target_02038514
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021e17a0[];
extern u8 target_020ca010[], target_021a2d5f[], target_021a2d4c[],
    target_021a4d24[];
void ShowControlWithParams(u8 *, int, int, int, int), SetSoundModeBySetting(u8 *, int),
    StopSoundStreamIfActive(u8 *), CallResetPitchDetector(u8 *);
}
extern "C" {
extern u8 gSaveManager[], gSaveManagerHigh[];
extern int target_021a5850;
void CommitSaveWithWorkerSync(u8 *), OpenSceneActionPrompt_021e0b70(u8 *, u8 *),
    SetEntryAnimation(u8 *, int, int), SetMenuMessageTextExpanded(u8 *, int),
    SetControlVisibility(u8 *, int), MoveSpriteToObjectPos(u8 *, u8 *, int, int);
}

extern "C" void ShowProfileMenuPrompt(u8 *s, u8 *w) {
  if (s[0x11be1])
    OpenSceneActionPrompt_021e0b70(s, w);
  else {
    int msg = GetMessageString(gMessageBank, 0x18000f);
    SizePromptToText(s, s + 0x2514, msg, 768, 1, 11, 12, 20);
    MemberCallbackRecord cb = gNoCallback;
    ConfigurePromptWindow_02038514(s, cb, gNoCallback);
  }
}
