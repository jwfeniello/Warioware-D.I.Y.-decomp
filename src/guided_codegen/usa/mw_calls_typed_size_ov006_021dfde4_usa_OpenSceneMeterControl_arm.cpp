/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenSceneMeterControl ov006_021dfde4_usa_OpenSceneMeterControl
#define ShowControlWithParams target_02012198
#define SetSoundModeBySetting target_020060b8
#define StopSoundStreamIfActive target_020183dc
#define CallResetPitchDetector target_02017b9c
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

extern "C" void OpenSceneMeterControl(u8 *s, u8 *w) {
  ActivateButtonAndPlaySound(s, w, 0, 1, 0);
  ShowControlWithParams(s + 0x5438, 2, 16, 8, 1);
  MemberCallbackRecord next = target_021e17a0[35];
  next.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 0x54ec) = next;
  int enabled = s[0x11be0] ? 1 : 0;
  *(int *)(s + 0x11be8) = enabled;
  SetSoundModeBySetting(target_020ca010, enabled);
}
