/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishWidgetPairTransition ov016_021e2268_usa_FinishWidgetPairTransition
#define gNoCallback target_020bfc00
#define gEditLock target_021a2c24
#define ShowControlWithParams target_02012198
#define ResetMenuSoundState target_02005f8c
#define StartWidgetPulseAnimation target_021e2cb0
#define RestartControlAnimation target_0200f274
#define MoveWidgetToAbsolutePosition target_0200efac
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_021e53f0[], gNoCallback;
extern int gEditLock;
extern u8 target_0219f010[], target_020ca010[];
void StartWidgetPulseAnimation(u8 *, u8 *), RestartControlAnimation(u8 *, int),
    MoveWidgetToAbsolutePosition(u8 *, int, int, int, int), PlaySoundEffect(u8 *, int),
    ShowControlWithParams(u8 *, int, int, int, int), ResetMenuSoundState(u8 *, int);
}

extern "C" void FinishWidgetPairTransition(u8 *s,
                                                              u8 *widget) {
  *(MemberCallbackRecord *)(widget + 0x5c) = gNoCallback;
  *(MemberCallbackRecord *)(widget + 0xb4) = gNoCallback;
  ShowControlWithParams(s + 0xc2d4, 2, 16, 1, 1);
  if (gEditLock != 3) {
    MemberCallbackRecord action = target_021e53f0[32];
    action.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0xc388) = action;
  } else {
    MemberCallbackRecord action = target_021e53f0[31];
    action.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0xc388) = action;
  }
  *(int *)(target_0219f010 + 0xd8) = 0;
  target_0219f010[0xd3] = 0;
  ResetMenuSoundState(target_020ca010, 16);
}
