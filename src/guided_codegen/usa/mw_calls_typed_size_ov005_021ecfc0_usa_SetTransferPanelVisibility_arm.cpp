/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferPanelVisibility ov005_021ecfc0_usa_SetTransferPanelVisibility
#define SeekControlAnimationToEnd target_0200e360
#define SetTransferWidgetAnimations target_022025a8
#define SetControlVisibility target_0200ea20
#define SetTransferPromptEnabled target_02201bec
#define SetTransferSlotEnabled target_0220185c
#define ShowTransferModePanelLayout target_021fa784
#define HideTransferPanel target_02202e40
#define SetTransferSelectionPreview target_02201e48
#define MemCopyAsm target_020956d8
#define FocusTransferRecordEntry target_021ede64
#define SetSpriteAnimationIndex target_0200aa2c
#define HideTransferPanelControls4 target_02202574
#define ConfigureTransferPrompt target_021fff34
#define StartTransferPromptAction target_021fc26c
#define ShowTransferMenuPrompt target_021fcb2c
#define ConfigurePromptWindow_020386ec target_020386ec
#define PlaySoundEffect target_02005ba4
#define RequestTransferChannelItem target_021ff748
#define QueueTransferChannelRequest target_021ff5e0
#define SelectTransferDialogSprites target_021fc8ec
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_02204fa0[], target_02205fa0[],
    target_02205e38;
void ConfigureTransferPrompt(u8 *, int, int, MemberCallbackRecord),
    StartTransferPromptAction(u8 *, MemberCallbackRecord),
    ShowTransferMenuPrompt(u8 *, int, u8 *, u8 *),
    ConfigurePromptWindow_020386ec(u8 *, u8 *, MemberCallbackRecord),
    PlaySoundEffect(u8 *, int), RequestTransferChannelItem(u8 *, u8),
    QueueTransferChannelRequest(u8 *, int, u8 *, int);
u8 *SelectTransferDialogSprites(u8 *, int);
}
extern "C" {
extern int target_021a2b80, target_021a2bd0, target_021a2bd8;
extern u8 *target_021a2b90, *target_021a2bb8;
void SetTransferPromptEnabled(u8 *, int, int), SetTransferSlotEnabled(u8 *, int, int, int),
    SetTransferWidgetAnimations(u8 *, int), ShowTransferModePanelLayout(u8 *, int),
    HideTransferPanel(u8 *), SetTransferSelectionPreview(u8 *, int, int, int),
    MemCopyAsm(u8 *, u8 *, int), SetControlVisibility(u8 *, int),
    FocusTransferRecordEntry(u8 *, u8 *), SeekControlAnimationToEnd(u8 *),
    target_021eda80(u8 *, int, int), SetSpriteAnimationIndex(u8 *, int),
    HideTransferPanelControls4(u8 *);
}
struct Button {
  u8 data[0x170];
};

extern "C" void SetTransferPanelVisibility(u8 *s, int show,
                                                              int reset,
                                                              int busy) {
  if (busy)
    return;
  if (show) {
    SetTransferPromptEnabled(s, 1, 1);
    *(MemberCallbackRecord *)(s + 0x28d5c) = target_02204fa0[122];
    SetTransferSlotEnabled(s, 1, 1, 0);
    SetTransferWidgetAnimations(s, 4);
    if (reset) {
      target_021a2b80 = 0;
      target_021a2bd0 = 0;
    }
    ShowTransferModePanelLayout(s, 13);
    HideTransferPanel(s);
  } else if (!reset) {
    SetTransferWidgetAnimations(s, 3);
    SetTransferSelectionPreview(s, 0, 0, 0);
    if (!target_021a2bd8)
      MemCopyAsm(target_021a2bb8, target_021a2b90 + 0x964, 1536);
  }
  SetControlVisibility(s + 0x6bec, !show && !reset);
  if (show)
    FocusTransferRecordEntry(
        s, s + 0x6e74 + (target_021a2b80 + 14 + target_021a2bd0 * 3) * 0x170);
  SeekControlAnimationToEnd((u8 *)(((Button *)(s + 0x4adc)) + 5));
  SeekControlAnimationToEnd((u8 *)(((Button *)(s + 0x4adc)) + 6));
  SeekControlAnimationToEnd((u8 *)(((Button *)(s + 0x4adc)) + 7));
  target_021eda80(s, show, 1);
  u8 *button = (u8 *)(((Button *)(s + 0x6e74)) + 13);
  SetControlVisibility(button, show);
  SetSpriteAnimationIndex(button + 0xc8, target_021a2bd8 == 0 ? 133 : 134);
  HideTransferPanelControls4(s);
}
