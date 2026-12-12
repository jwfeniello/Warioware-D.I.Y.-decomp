/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectProfileMenuItem ov006_021e0e64_usa_SelectProfileMenuItem
#define SetEntryAnimation target_02011960
#define SetControlVisibility target_0200ea20
#define SetMenuMessageTextExpanded target_02043ae4
#define MoveSpriteToObjectPos target_0200f144
#define ShowControlWithParams target_02012198
#define SetSoundModeBySetting target_020060b8
#define StopSoundStreamIfActive target_020183dc
#define CallResetPitchDetector target_02017b9c
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define CommitSaveWithWorkerSync target_0202c25c
#define OpenSceneActionPrompt_021e0b70 target_021e0b70
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ActivateButtonAndPlaySound target_02037bd4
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
struct Widget {
  u8 before[32];
  u8 low : 7, disabled : 1;
  u8 rest[335];
};

extern "C" void SelectProfileMenuItem(u8 *s, int index) {
  for (int i = 0; i < 6; i++) {
    u8 *w = s + 0x2600 + i * 368;
    ((Widget *)w)->disabled = 0;
    SetEntryAnimation(w, 0, 0);
  }
  (*(int *)(s + 0x11be4)) = index;
  if (index >= 0 && index < 6) {
    SetMenuMessageTextExpanded(s + 0x23e8,
                    GetMessageString(gMessageBank, 0x180001 + index));
    SetControlVisibility(s + 0x2ea0, 1);
    MoveSpriteToObjectPos(s + 0x2ea0, s + 0x2600 + (*(int *)(s + 0x11be4)) * 368, 8,
                    4);
    ActivateButtonAndPlaySound(s, s + 0x2ea0, 0, (*(int *)(s + 0x11be4)), 0);
    ((Widget *)(s + 0x2600))[(*(int *)(s + 0x11be4))].disabled = 1;
    SetEntryAnimation(s + 0x2600 + (*(int *)(s + 0x11be4)) * 368, 0, 1);
  } else
    SetControlVisibility(s + 0x2ea0, 0);
}
