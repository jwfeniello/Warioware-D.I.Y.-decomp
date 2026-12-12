/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTransferModePanel ov005_021e4690_usa_ShowTransferModePanel
#define SetTransferSlotEnabled target_0220185c
#define SetControlVisibility target_0200ea20
#define SetTransferPanelMode target_021e4b50
#define ShowTransferSelectionMarker target_02201c10
#define DrawTransferModeTilemap target_021fb9c4
#define SetTransferWidgetAnimations target_022025a8
#define ShowTransferModePanelLayout target_021fa784
#define IsTransferIdleFlagClear target_0220286c
#define SetTransferDialogText target_021fc71c
#define ResetTransferPromptFields target_021fff00
#define ResetTransferModeWidgets2To4 target_021e4b0c
#define SetTransferPromptEnabled target_02201bec
#define ReleaseTransferChannelItem target_021e6cbc
#define ConfigureTransferPrompt target_021fff34
#define ResetTransferChoiceWidgets5To6 target_021e8744
#define ShowTransferChoiceMessage target_021e8788
#define ConfigureTransferSceneLayers target_021fa5b0
#define ResetTransferSelectionWidgets7To10 target_021ea668
#define ShowTransferSelectionDialog_021ea6ac target_021ea6ac
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
typedef MemberCallbackRecord CB;
struct Widget {
  u8 data[0x170];
};
extern "C" {
extern CB target_02204fa0[];
void DrawTransferModeTilemap(u8 *), SetTransferPromptEnabled(u8 *, int, int),
    SetTransferSlotEnabled(u8 *, int, int, int), SetTransferWidgetAnimations(u8 *, int),
    ReleaseTransferChannelItem(u8 *), ShowTransferModePanelLayout(u8 *, int),
    SetControlVisibility(void *, int), ConfigureTransferPrompt(u8 *, int, int, CB),
    ResetTransferChoiceWidgets5To6(u8 *), ShowTransferChoiceMessage(u8 *, void *);
}
extern "C" {
int IsTransferIdleFlagClear(u8 *);
void ConfigureTransferSceneLayers(u8 *, int), ShowTransferSelectionMarker(u8 *, int, void *, int),
    ResetTransferSelectionWidgets7To10(u8 *), ShowTransferSelectionDialog_021ea6ac(u8 *, void *);
}
extern "C" {
extern CB target_02205fa0[];
extern u8 target_022082b0[];
void SetTransferDialogText(u8 *, void *, int), ResetTransferPromptFields(u8 *),
    ResetTransferModeWidgets2To4(u8 *), SetTransferPanelMode(u8 *, void *, int, int);
}

extern "C" void ShowTransferModePanel(u8 *s, int show,
                                                         int reset, int busy) {
  if (busy)
    return;
  if (show) {
    *(int *)(s + 0x28d50) = 2;
    DrawTransferModeTilemap(s);
    SetTransferDialogText(s, target_022082b0, 0);
    int disable = reset || !IsTransferIdleFlagClear(s);
    SetTransferSlotEnabled(s, 0, 1, disable);
    SetTransferSlotEnabled(s, 1, 0, 1);
    SetTransferSlotEnabled(s, 2, 1, disable);
    SetTransferSlotEnabled(s, 3, 0, disable);
    SetTransferSlotEnabled(s, 4, 0, disable);
    SetTransferSlotEnabled(s, 5, 0, disable);
    SetTransferSlotEnabled(s, 6, 0, disable);
    SetTransferSlotEnabled(s, 7, 0, disable);
    SetTransferSlotEnabled(s, 8, 0, disable);
    SetTransferSlotEnabled(s, 10, 0, disable);
    SetTransferSlotEnabled(s, 9, 0, disable);
    SetTransferSlotEnabled(s, 11, 0, disable);
    SetTransferSlotEnabled(s, 12, 1, disable);
    SetTransferSlotEnabled(s, 13, 0, disable);
    SetTransferSlotEnabled(s, 14, 0, disable);
    *(CB *)(s + 0x28d64) = target_02205fa0[60];
    *(CB *)(s + 0x28db4) = target_02205fa0[59];
    SetTransferWidgetAnimations(s, 0);
    ShowTransferSelectionMarker(s, 0, &((Widget *)(s + 0x6e74))[2], 0);
    ShowTransferSelectionMarker(s, 1, &((Widget *)(s + 0x6e74))[3], 0);
    ShowTransferModePanelLayout(s, *(int *)(s + 0x6c10) <= 0 ? 2 : 3);
    SetControlVisibility(s + 0x6bec, 1);
    ResetTransferPromptFields(s);
  }
  SetControlVisibility(&((Widget *)(s + 0x6e74))[2], show);
  SetControlVisibility(&((Widget *)(s + 0x6e74))[3], show);
  SetControlVisibility(&((Widget *)(s + 0x6e74))[4], show);
  ResetTransferModeWidgets2To4(s);
  if (show) {
    int mode = *(int *)(s + 0x25e4);
    *(int *)(s + 0x25e4) = -1;
    switch (mode) {
    case 0:
      SetTransferPanelMode(s, &((Widget *)(s + 0x6e74))[2], 0, 458781);
      break;
    case 1:
      SetTransferPanelMode(s, &((Widget *)(s + 0x6e74))[3], 1, 458779);
      break;
    case 2:
      SetTransferPanelMode(s, &((Widget *)(s + 0x6e74))[4], 2, 458780);
      break;
    }
  }
}
