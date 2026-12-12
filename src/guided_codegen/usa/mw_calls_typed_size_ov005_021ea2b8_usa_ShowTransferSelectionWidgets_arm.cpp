/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTransferSelectionWidgets ov005_021ea2b8_usa_ShowTransferSelectionWidgets
#define SetTransferSlotEnabled target_0220185c
#define SetControlVisibility target_0200ea20
#define ShowTransferSelectionMarker target_02201c10
#define DrawTransferModeTilemap target_021fb9c4
#define SetTransferWidgetAnimations target_022025a8
#define ShowTransferModePanelLayout target_021fa784
#define IsTransferIdleFlagClear target_0220286c
#define ConfigureTransferSceneLayers target_021fa5b0
#define ResetTransferSelectionWidgets7To10 target_021ea668
#define ShowTransferSelectionDialog_021ea6ac target_021ea6ac
#define SetTransferPromptEnabled target_02201bec
#define ReleaseTransferChannelItem target_021e6cbc
#define ConfigureTransferPrompt target_021fff34
#define ResetTransferChoiceWidgets5To6 target_021e8744
#define ShowTransferChoiceMessage target_021e8788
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

extern "C" void ShowTransferSelectionWidgets(u8 *s, int show,
                                                                int reset,
                                                                int busy) {
  if (busy)
    return;
  if (show) {
    *(int *)(s + 0x28d50) = 3;
    DrawTransferModeTilemap(s);
    *(CB *)(s + 0x28d5c) = target_02204fa0[391];
    SetTransferSlotEnabled(s, 1, 1, 0);
    *(CB *)(s + 0x28d64) = target_02204fa0[390];
    SetTransferSlotEnabled(s, 2, 1, 0);
    if (!IsTransferIdleFlagClear(s)) {
      SetTransferSlotEnabled(s, 1, 1, 1);
      SetTransferSlotEnabled(s, 2, 1, 1);
    }
    SetTransferWidgetAnimations(s, 0);
    if (reset)
      *(int *)(s + 0x25ec) = 0;
    ShowTransferModePanelLayout(s, 2);
    ConfigureTransferSceneLayers(s, 1);
    ShowTransferSelectionMarker(s, 0, &((Widget *)(s + 0x6e74))[7], 1);
    ShowTransferSelectionMarker(s, 1, &((Widget *)(s + 0x6e74))[8], 1);
    ShowTransferSelectionMarker(s, 2, &((Widget *)(s + 0x6e74))[9], 1);
    s[0x25f4] = 0;
  }
  SetControlVisibility(&((Widget *)(s + 0x6e74))[7], show);
  SetControlVisibility(&((Widget *)(s + 0x6e74))[8], show);
  SetControlVisibility(&((Widget *)(s + 0x6e74))[9], show);
  SetControlVisibility(&((Widget *)(s + 0x6e74))[10], show);
  ResetTransferSelectionWidgets7To10(s);
  if (show) {
    int index = 7;
    switch (*(int *)(s + 0x25ec)) {
    case 0:
      index = 7;
      break;
    case 1:
      index = 8;
      break;
    case 2:
      index = 9;
      break;
    case 3:
      index = 10;
      break;
    }
    ShowTransferSelectionDialog_021ea6ac(s, &((Widget *)(s + 0x6e74))[index]);
  }
}
