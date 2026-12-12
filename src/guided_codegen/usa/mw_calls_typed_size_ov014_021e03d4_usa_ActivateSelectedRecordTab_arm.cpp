/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateSelectedRecordTab ov014_021e03d4_usa_ActivateSelectedRecordTab
#define ActivateButtonAndPlaySound target_02037bd4
#define gMessageBank target_021a2760
#define IsRecordTabAvailable target_021e25fc
#define IsSceneModeFlagSet_021e2648 target_021e2648
#define ShowControlWithParams target_02012198
#define ResetMenuSoundState target_02005f8c
#define RestartControlAnimation target_0200f274
#define SetControlVisibility target_0200ea20
#define DrawEditorPromptBackground target_02038ca0
#define GetMessageString target_0200c3cc
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
struct Flags {
  u8 enabled : 1, other : 7;
};
extern "C" {
extern int target_021a2c10, target_021a2c28;
extern u8 target_020ca010[], gMessageBank[];
extern MemberCallbackRecord target_021e2c00[];
int IsRecordTabAvailable(u8 *, int), IsSceneModeFlagSet_021e2648(u8 *);
void ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int),
    ShowControlWithParams(u8 *, int, int, int, int), ResetMenuSoundState(u8 *, int),
    RestartControlAnimation(u8 *, int), SetControlVisibility(u8 *, int),
    DrawEditorPromptBackground(u8 *, u8 *, u8 *);
u8 *GetMessageString(u8 *, int);
}

extern "C" void ActivateSelectedRecordTab(u8 *s,
                                                             u8 *widget) {
  switch (target_021a2c10) {
  case 0:
    ActivateButtonAndPlaySound(s, widget, 0, !IsRecordTabAvailable(s, target_021a2c28) ? 1 : 3,
                    0);
    ShowControlWithParams(s + 0x69c4, 2, 16, 1, 1);
    {
      MemberCallbackRecord action = target_021e2c00[35];
      action.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(s + 0x6a78) = action;
    }
    ResetMenuSoundState(target_020ca010, 16);
    break;
  case 1:
    ActivateButtonAndPlaySound(s, widget, 0, !IsSceneModeFlagSet_021e2648(s) ? 1 : 3, 0);
    RestartControlAnimation(s + 56, 8);
    {
      MemberCallbackRecord action = target_021e2c00[9];
      action.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(s + 0xec) = action;
    }
    s[88] |= 128;
    SetControlVisibility(s + 0xc84, 1);
    ((Flags *)(s + 0xcb0))->enabled = 1;
    DrawEditorPromptBackground(s, s + 0x24d8, GetMessageString(gMessageBank, 0x1a000a));
    break;
  }
}
