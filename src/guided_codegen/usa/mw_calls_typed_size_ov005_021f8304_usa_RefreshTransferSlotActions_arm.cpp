/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshTransferSlotActions ov005_021f8304_usa_RefreshTransferSlotActions
#define SetTransferSlotEnabled target_0220185c
#define ResetAnimationIfActive target_0200e460
#define GetMessageString target_0200c3cc
#define StartTransferPromptAnimation target_02202800
#define SetTransferDialogText target_021fc71c
#define HideTransferPanelControls3 target_02201c78
#define SetControlVisibility target_0200ea20
#define HideTransferPanelControls4 target_02202574
#define ShowTransferModeIndicator target_0220356c
#define ShowTransferModePanel target_021e4690
#define DrawTransferMessageText target_021e452c
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
typedef MemberCallbackRecord CB;
extern "C" {
extern CB target_02205fa0[], target_02204fa0[];
extern u8 target_021a2760[];
int GetMessageString(u8 *, int);
void StartTransferPromptAnimation(u8 *), SetTransferDialogText(u8 *, int, int),
    SetTransferSlotEnabled(u8 *, int, int, int), HideTransferPanelControls3(u8 *),
    SetControlVisibility(u8 *, int), HideTransferPanelControls4(u8 *),
    ShowTransferModeIndicator(u8 *, int, int), ShowTransferModePanel(u8 *, int, int, int),
    DrawTransferMessageText(u8 *, int, int);
}
struct Widget {
  u8 data[368];
};
struct Menu {
  u8 pad[0x4adc];
  Widget buttons[12];
};
extern "C" {
extern int target_021a2b84, target_021a2bc8;
extern u8 *target_021a2b90;
void ResetAnimationIfActive(u8 *);
}

extern "C" void RefreshTransferSlotActions(u8 *s) {
  SetTransferSlotEnabled(s, 7, 0, 0);
  SetTransferSlotEnabled(s, 8, 0, 0);
  SetTransferSlotEnabled(s, 10, 0, 0);
  SetTransferSlotEnabled(s, 9, 0, 0);
  if (target_021a2b84 < 0)
    return;
  if ((target_021a2b90 + (target_021a2b84 + target_021a2bc8 * 5))[0x69a]) {
    *(CB *)(s + 167308) = target_02204fa0[35];
    SetTransferSlotEnabled(s, 7, 1, 0);
    *(CB *)(s + 167316) = target_02204fa0[12];
    SetTransferSlotEnabled(s, 8, 1, 0);
    if (s[0x254f]) {
      ResetAnimationIfActive(((Widget *)(s + 0x4adc))[7].data);
      ResetAnimationIfActive(((Widget *)(s + 0x4adc))[8].data);
    }
  } else {
    *(CB *)(s + 167332) = target_02204fa0[145];
    SetTransferSlotEnabled(s, 10, 1, 0);
    *(CB *)(s + 167324) = target_02204fa0[144];
    SetTransferSlotEnabled(s, 9, 1, 0);
    if (s[0x254f]) {
      ResetAnimationIfActive(((Widget *)(s + 0x4adc))[10].data);
      ResetAnimationIfActive(((Widget *)(s + 0x4adc))[9].data);
    }
  }
}
