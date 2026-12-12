/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateSelectedSceneWidget_021e1304 ov016_021e1304_usa_ActivateSelectedSceneWidget
#define SetControlVisibility target_0200ea20
#define RestartControlAnimation target_0200f274
#define SumAnimFrameDurations target_0204f2b4
#define GetArrayElement16 target_02088374
#define gNoCallback target_020bfc00
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern int target_021a2c90;
extern MemberCallbackRecord target_021e53f0[];
void SetControlVisibility(u8 *, int), RestartControlAnimation(u8 *, unsigned short);
int SumAnimFrameDurations(int), GetArrayElement16(void *, unsigned short);
}

extern "C" void ActivateSelectedSceneWidget_021e1304(u8 *s,
                                                               u8 *widget) {
  *(MemberCallbackRecord *)(widget + 0xb4) = gNoCallback;
  SetControlVisibility(s + 23944, 1);
  SetControlVisibility(s + 24312, 1);
  *(int *)(s + 24188) = 1;
  *(int *)(s + 24556) = 1;
  unsigned short value = SumAnimFrameDurations(GetArrayElement16(
      *(void **)(s + 0x24d4),
      ((*(unsigned short **)(s + 24316)) + target_021a2c90)[4]));
  RestartControlAnimation(s + 24312, value);
  MemberCallbackRecord cb = target_021e53f0[54];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 24492) = cb;
}
