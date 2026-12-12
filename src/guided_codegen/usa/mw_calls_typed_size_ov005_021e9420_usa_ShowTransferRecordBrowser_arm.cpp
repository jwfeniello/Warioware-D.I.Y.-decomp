/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTransferRecordBrowser ov005_021e9420_usa_ShowTransferRecordBrowser
#define SetControlVisibility target_0200ea20
#define SetTransferSlotEnabled target_0220185c
#define SetTransferPromptEnabled target_02201bec
#define ConfigureTransferPrompt target_021fff34
#define SetTransferDialogText target_021fc71c
#define SetTransferSelectionAnimation target_021fce78
#define SetTransferSelectionPreview target_02201e48
#define SetTransferSelectionControlVisibility target_02201cac
#define DisableAllTransferSlots target_0220193c
#define DrawTransferModeTilemap target_021fb9c4
#define SetTransferWidgetAnimations target_022025a8
#define ReleaseTransferChannelItem target_021e6cbc
#define ShowTransferModePanelLayout target_021fa784
#define ResetTransferChoiceWidgets5To6 target_021e8744
#define ShowTransferChoiceMessage target_021e8788
#define GetMessageString target_0200c3cc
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
extern int target_021a2b80;
void SetTransferDialogText(u8 *, int, int), SetTransferSelectionAnimation(u8 *, int, int, int),
    target_021fcbf4(u8 *, int, int, int, int),
    SetTransferSelectionPreview(u8 *, int, int, int), SetTransferSelectionControlVisibility(u8 *, int, int),
    DisableAllTransferSlots(u8 *);
}

extern "C" void ShowTransferRecordBrowser(u8 *s, int show,
                                                             int reset,
                                                             int busy) {
  int visible = 0;
  if (!show && !reset)
    visible = 1;
  if (busy)
    return;
  if (show) {
    SetTransferPromptEnabled(s, 1, 0);
    SetTransferDialogText(s, GetMessageString(target_021a2760, 0x70038), 0);
    SetTransferSlotEnabled(s, 2, 0, reset);
    if (reset) {
      SetTransferSlotEnabled(s, 1, 1, reset);
      SetTransferSlotEnabled(s, 3, 1, reset);
    }
    *(CB *)(s + 0x28d5c) = target_02204fa0[419];
    *(CB *)(s + 0x28d6c) = target_02204fa0[418];
    *(int *)(s + 0x25c8) = 0;
    SetTransferSelectionAnimation(s, *(int *)(s + 0x25c8), 0, 0);
    target_021a2b80 = 0;
    s[0x25aa] = 1;
    target_021fcbf4(s, 0, s[0x25aa], *(int *)(s + 0x25c8), -1);
    s[0x264c] &= ~128;
    if (reset)
      SetControlVisibility(s + 0x10474, 1);
    ConfigureTransferPrompt(s, 1, 1, target_02204fa0[417]);
  } else if (!reset) {
    SetControlVisibility(s + 0x191f4, 0);
    SetTransferSelectionPreview(s, 0, 1, 0);
    SetControlVisibility(s + 0x45b4, 0);
    SetControlVisibility(s + 0x10474, 0);
    SetTransferSelectionControlVisibility(s, 0, 1);
    DisableAllTransferSlots(s);
  }
  SetControlVisibility(s + 0x6bec, visible);
  SetControlVisibility(s + 0x6cc4, visible);
  SetControlVisibility(s + 0x6d9c, visible);
}
