/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateAveragedSceneMeter ov006_021e0174_usa_UpdateAveragedSceneMeter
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
struct Meter {
  u8 before[0x11bc0];
  int history[8];
};

extern "C" void UpdateAveragedSceneMeter(u8 *s) {
  for (int i = 7; i > 0; i--) {
    *(int *)(s + i * 4 + 0x11bc0) = ((int *)(s + i * 4 + 0x11bc0))[-1];
  }
  int value;
  if (*(unsigned *)(s + 0x11bec) < 180)
    value = 0;
  else
    value = 128 + (*(int *)(s + 0x11b48) >> 8);
  *(int *)(s + 0x11bc0) = value;
  int total = 0;
  for (int i = 0; i < 8; i++)
    total += *(int *)(s + i * 4 + 0x11bc0);
  int mean = total / 8;
  int level;
  if (mean > 197)
    level = 4;
  else if (mean > 176)
    level = 3;
  else if (mean > 162)
    level = 2;
  else if (mean > 150)
    level = 1;
  else
    level = 0;
  ActivateButtonAndPlaySound(s, s + 0x3f88, 0, level, 0);
}
