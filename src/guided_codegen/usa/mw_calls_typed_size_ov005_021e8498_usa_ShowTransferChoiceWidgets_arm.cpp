/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTransferChoiceWidgets_021e8498 ov005_021e8498_usa_ShowTransferChoiceWidgets
#define SetControlVisibility target_0200ea20
#define SetTransferSlotEnabled target_0220185c
#define DrawTransferModeTilemap target_021fb9c4
#define SetTransferPromptEnabled target_02201bec
#define SetTransferWidgetAnimations target_022025a8
#define ReleaseTransferChannelItem target_021e6cbc
#define ShowTransferModePanelLayout target_021fa784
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

extern "C" void ShowTransferChoiceWidgets_021e8498(u8 *s, int show,
                                                             int reset,
                                                             int busy) {
  if (busy)
    return;
  if (show) {
    *(int *)(s + 0x28d50) = 11;
    DrawTransferModeTilemap(s);
    SetTransferPromptEnabled(s, 1, 0);
    *(CB *)(s + 0x28d5c) = target_02204fa0[460];
    SetTransferSlotEnabled(s, 1, 1, 0);
    *(CB *)(s + 0x28d64) = target_02204fa0[463];
    SetTransferSlotEnabled(s, 2, 1, 0);
    SetTransferWidgetAnimations(s, 0);
    if (reset) {
      *(int *)(s + 0x25e8) = 1;
      ReleaseTransferChannelItem(*(u8 **)(s + 0x28e7c));
    }
    ShowTransferModePanelLayout(s, 2);
    SetControlVisibility(s + 0x6bec, 1);
    ConfigureTransferPrompt(s, 1, 1, target_02204fa0[472]);
  }
  SetControlVisibility(&((Widget *)(s + 0x6e74))[5], show);
  SetControlVisibility(&((Widget *)(s + 0x6e74))[6], show);
  ResetTransferChoiceWidgets5To6(s);
  if (show) {
    int index = 5;
    int type = *(int *)(s + 0x25e8);
    if (type == 0)
      index = 5;
    else if (type == 1)
      index = 6;
    ShowTransferChoiceMessage(s, &((Widget *)(s + 0x6e74))[index]);
  }
}
