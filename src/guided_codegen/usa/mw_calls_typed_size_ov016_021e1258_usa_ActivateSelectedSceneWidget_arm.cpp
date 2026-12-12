/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateSelectedSceneWidget_021e1258 ov016_021e1258_usa_ActivateSelectedSceneWidget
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

extern "C" void ActivateSelectedSceneWidget_021e1258(u8 *s,
                                                               u8 *widget) {
  *(MemberCallbackRecord *)(widget + 0xb4) = gNoCallback;
  SetControlVisibility(s + 23576, 1);
  *(int *)(s + 23820) = 1;
  unsigned short value = SumAnimFrameDurations(GetArrayElement16(
      *(void **)(s + 0x24d4),
      ((*(unsigned short **)(s + 23580)) + target_021a2c90)[4]));
  RestartControlAnimation(s + 23576, value);
  MemberCallbackRecord cb = target_021e53f0[53];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 23756) = cb;
}
