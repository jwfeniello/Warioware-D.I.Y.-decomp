/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseSceneMeterControl ov006_021e023c_usa_CloseSceneMeterControl
#define ShowControlWithParams target_02012198
#define StopSoundStreamIfActive target_020183dc
#define CallResetPitchDetector target_02017b9c
#define SetSoundModeBySetting target_020060b8
#define ActivateButtonAndPlaySound target_02037bd4
#define gNoCallback target_020bfc00
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021e17a0[];
extern u8 target_020ca010[], target_021a2d5f[], target_021a2d4c[],
    target_021a4d24[];
void ShowControlWithParams(u8 *, int, int, int, int), SetSoundModeBySetting(u8 *, int),
    StopSoundStreamIfActive(u8 *), CallResetPitchDetector(u8 *);
}

extern "C" void CloseSceneMeterControl(u8 *s, u8 *w) {
  ActivateButtonAndPlaySound(s, w, 0, 1, 0);
  *(MemberCallbackRecord *)(s + 0x94) = gNoCallback;
  ShowControlWithParams(s + 0x5438, 2, 16, 8, 1);
  MemberCallbackRecord next = target_021e17a0[31];
  next.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 0x54ec) = next;
  StopSoundStreamIfActive(s + 0x10b88);
  CallResetPitchDetector(s + 0x10bb8);
}
