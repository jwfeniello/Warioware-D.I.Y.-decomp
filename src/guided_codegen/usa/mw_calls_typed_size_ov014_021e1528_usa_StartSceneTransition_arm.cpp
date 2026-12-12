/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartSceneTransition ov014_021e1528_usa_StartSceneTransition
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_021e2c00[];
extern int target_021a2c24;
extern u8 target_020ca010[];
void ResetMenuSoundState(u8 *, int), ShowControlWithParams(u8 *, int, int, int, int);
}

extern "C" void StartSceneTransition(u8 *s) {
  ShowControlWithParams(s + 0x69c4, 2, 16, 1, 1);
  MemberCallbackRecord action = target_021e2c00[20];
  action.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 0x6a78) = action;
  if (target_021a2c24 != 0 && target_021a2c24 != 4)
    ResetMenuSoundState(target_020ca010, 16);
}
