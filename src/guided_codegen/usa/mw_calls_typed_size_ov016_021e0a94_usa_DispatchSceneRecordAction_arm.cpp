/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DispatchSceneRecordAction ov016_021e0a94_usa_DispatchSceneRecordAction
#define ActivateButtonAndPlaySound target_02037bd4
#define SetAnimationActive target_0200ee2c
#define RestartControlAnimation target_0200f274
#define StartWidgetFadeInAnimation target_02042710
#define ShowControlWithParams target_02012198
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_021e53f0[];
void ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int), SetAnimationActive(u8 *, int),
    RestartControlAnimation(u8 *, int), StartWidgetFadeInAnimation(u8 *),
    ShowControlWithParams(u8 *, int, int, int, int);
}

extern "C" void DispatchSceneRecordAction(u8 *s,
                                                             u8 *widget) {
  s[88] |= 128;
  switch (*(int *)(s + 0xc6c0)) {
  case 2:
    ActivateButtonAndPlaySound(s, widget, 0, 1, 0);
    *(int *)(s + 0xc6c4) = 1;
    SetAnimationActive(s + 0xc84, 0);
    RestartControlAnimation(s + 56, 8);
    {
      MemberCallbackRecord action = target_021e53f0[16];
      action.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(s + 0xec) = action;
    }
    break;
  case 3:
    ActivateButtonAndPlaySound(s, widget, 0, 1, 0);
    *(int *)(s + 0xc6c4) = 2;
    SetAnimationActive(s + 0xc84, 0);
    RestartControlAnimation(s + 56, 8);
    {
      MemberCallbackRecord action = target_021e53f0[14];
      action.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(s + 0xec) = action;
    }
    break;
  case 4:
    *(int *)(s + 0xc6c4) = 3;
    StartWidgetFadeInAnimation(s + 0x94d8);
    {
      MemberCallbackRecord action = target_021e53f0[61];
      action.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(s + 0x978c) = action;
    }
    *(int *)(s + 0xc39c) = 16;
    ShowControlWithParams(s + 0xc2d4, 2, 16, 8, 1);
    {
      MemberCallbackRecord action = target_021e53f0[9];
      action.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(s + 0xc388) = action;
    }
    break;
  }
}
