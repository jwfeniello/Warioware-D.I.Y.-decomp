/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SlideWidgetPairOffscreen ov016_021e21d0_usa_SlideWidgetPairOffscreen
#define gNoCallback target_020bfc00
#define RestartControlAnimation target_0200f274
#define MoveWidgetToAbsolutePosition target_0200efac
#define PlaySoundEffect target_02005ba4
#define gEditLock target_021a2c24
#define StartWidgetPulseAnimation target_021e2cb0
#define ShowControlWithParams target_02012198
#define ResetMenuSoundState target_02005f8c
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

extern "C" void SlideWidgetPairOffscreen(u8 *s, u8 *widget) {
  *(MemberCallbackRecord *)(widget + 0x5c) = gNoCallback;
  *(MemberCallbackRecord *)(widget + 0xb4) = gNoCallback;
  MoveWidgetToAbsolutePosition(s + 0x8ca0, -256, 0, 30, 2);
  RestartControlAnimation(s + 56, 60);
  {
    MemberCallbackRecord action = target_021e53f0[33];
    action.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0xec) = action;
  }
  PlaySoundEffect(s + 0x120, 250);
}
