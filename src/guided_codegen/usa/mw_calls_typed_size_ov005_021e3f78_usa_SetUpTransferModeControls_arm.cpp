/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpTransferModeControls ov005_021e3f78_usa_SetUpTransferModeControls
#define SetTransferSlotEnabled target_0220185c
#define SetControlVisibility target_0200ea20
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define StartTransferPromptAnimation target_02202800
#define SetTransferDialogText target_021fc71c
#define HideTransferPanelControls3 target_02201c78
#define HideTransferPanelControls4 target_02202574
#define ShowTransferModeIndicator target_0220356c
#define ShowTransferModePanel target_021e4690
#define DrawTransferMessageText target_021e452c
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
typedef MemberCallbackRecord CB;
extern "C" {
extern CB gNoCallback, target_02205fa0[], target_02204fa0[];
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void StartTransferPromptAnimation(u8 *, CB), SetTransferDialogText(u8 *, int, int),
    SetTransferSlotEnabled(u8 *, int, int, int), HideTransferPanelControls3(u8 *),
    SetControlVisibility(u8 *, int), HideTransferPanelControls4(u8 *),
    ShowTransferModeIndicator(u8 *, int, int), ShowTransferModePanel(u8 *, int, int, int),
    DrawTransferMessageText(u8 *, int, int);
}
struct Widget {
  u8 data[368];
};

extern "C" void SetUpTransferModeControls(u8 *s, u8 mode) {
  StartTransferPromptAnimation(s, gNoCallback);
  SetTransferDialogText(s, GetMessageString(gMessageBank, 0x7002f), 0);
  SetTransferSlotEnabled(s, 0, mode, 1);
  SetTransferSlotEnabled(s, 1, !mode, 1);
  SetTransferSlotEnabled(s, 2, 0, 1);
  SetTransferSlotEnabled(s, 11, mode, 1);
  SetTransferSlotEnabled(s, 12, 0, 1);
  *(CB *)(s + 0x28d5c) = target_02205fa0[66];
  *(CB *)(s + 0x28dac) = target_02204fa0[249];
  s[0x25df] = mode;
  *(int *)(s + 0x25e0) = 0;
  SetTransferSlotEnabled(s, 13, 1, 1);
  SetTransferSlotEnabled(s, 14, 0, 1);
  SetTransferSlotEnabled(s, 11, 0, 1);
  HideTransferPanelControls3(s);
  SetControlVisibility(((Widget *)(s + 0x6e74))[2].data, 0);
  SetControlVisibility(((Widget *)(s + 0x6e74))[3].data, 0);
  SetControlVisibility(((Widget *)(s + 0x6e74))[4].data, 0);
  SetControlVisibility(((Widget *)(s + 0x6e74))[0].data, 0);
  HideTransferPanelControls4(s);
  ShowTransferModeIndicator(s, 1, 1);
  ShowTransferModePanel(s, 0, 1, 0);
  DrawTransferMessageText(s, 0x700b2, 0x700b0);
}
