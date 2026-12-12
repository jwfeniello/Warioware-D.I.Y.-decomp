/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenAvailableMenuOption ov001_021df868_usa_OpenAvailableMenuOption
#define ArrangeSoundPreviewBank target_021e037c
#define ResetMenuSoundState target_02005f8c
#define ActivateButtonAndPlaySound target_02037bd4
#define ShowControlWithParams target_02012198
#define SetAnimationCallback target_0200ee5c
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern int target_021a2b88, ArrangeSoundPreviewBank[], target_020c94f4[];
extern u8 target_021a5840[], target_020ca010[];
extern MemberCallbackRecord target_021e0580[], target_020bfc00;
void ResetMenuSoundState(u8 *, int), ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int),
    ShowControlWithParams(u8 *, int, int, int, int),
    SetAnimationCallback(u8 *, int, MemberCallbackRecord);
}

extern "C" void OpenAvailableMenuOption(u8 *s, u8 *widget) {
  if (!target_021a5840[ArrangeSoundPreviewBank[target_021a2b88]])
    return;
  ResetMenuSoundState(target_020ca010, 16);
  ActivateButtonAndPlaySound(s, widget, 0, 1, 0);
  ShowControlWithParams(s + 0x409c, 2, 16, 1, 1);
  {
    MemberCallbackRecord action = target_021e0580[11];
    action.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0x40f8) = action;
  }
  {
    MemberCallbackRecord action = target_021e0580[2];
    action.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0x4150) = action;
  }
  target_020c94f4[78] = 29;
  SetAnimationCallback(s + 0x3f2c, 0, target_020bfc00);
  *(int *)(s + 0x4494) = 0;
}
