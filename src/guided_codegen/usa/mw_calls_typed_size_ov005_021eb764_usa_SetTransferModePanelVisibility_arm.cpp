/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferModePanelVisibility ov005_021eb764_usa_SetTransferModePanelVisibility
#define SetTransferSlotEnabled target_0220185c
#define SetTransferWidgetAnimations target_022025a8
#define SetControlVisibility target_0200ea20
#define SetTransferPromptEnabled target_02201bec
#define ShowTransferModePanelLayout target_021fa784
#define DrawTransferModeTilemap target_021fb9c4
#define SetTransferPromptCallback target_021fc004
#define CopyTilesWithDefault target_01ff87cc
#define ConfigureTransferSceneLayers target_021fa5b0
#define ResetTransferModeWidgets11To12 target_021ebcf4
#define SetupTransferModePanelText target_021ebd38
#define ConfigureTransferPrompt target_021fff34
#define StartTransferPromptAction target_021fc26c
#define ShowTransferMenuPrompt target_021fcb2c
#define ConfigurePromptWindow_020386ec target_020386ec
#define PlaySoundEffect target_02005ba4
#define RequestTransferChannelItem target_021ff748
#define QueueTransferChannelRequest target_021ff5e0
#define SelectTransferDialogSprites target_021fc8ec
#define HideTransferPanel target_02202e40
#define SetTransferSelectionPreview target_02201e48
#define MemCopyAsm target_020956d8
#define FocusTransferRecordEntry target_021ede64
#define SeekControlAnimationToEnd target_0200e360
#define SetSpriteAnimationIndex target_0200aa2c
#define HideTransferPanelControls4 target_02202574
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
    target_021eda80(u8 *, int, int), SetSpriteAnimationIndex(u8 *, short),
    HideTransferPanelControls4(u8 *);
}
struct Button {
  u8 data[0x170];
};
typedef void (*Clear)(u8 *, int);
extern "C" {
void DrawTransferModeTilemap(u8 *), SetTransferPromptCallback(u8 *, int, MemberCallbackRecord),
    CopyTilesWithDefault(u8 *, int, int), ConfigureTransferSceneLayers(u8 *, int),
    ResetTransferModeWidgets11To12(u8 *), SetupTransferModePanelText(u8 *, u8 *);
}

extern "C" void SetTransferModePanelVisibility(u8 *s,
                                                                  int show,
                                                                  int reset,
                                                                  int busy) {
  if (busy)
    return;
  int entering = 0;
  if (show && reset)
    entering = 1;
  int leaving = 0;
  if (!show && !reset)
    leaving = 1;
  if (show) {
    *(int *)(s + 0x28d50) = 5;
    DrawTransferModeTilemap(s);
    SetTransferPromptEnabled(s, 1, 1);
    MemberCallbackRecord cb = target_02204fa0[355];
    cb.encodedThisAdjustment -= 112;
    SetTransferPromptCallback(s, 1, cb);
    *(MemberCallbackRecord *)(s + 0x28d5c) = target_02204fa0[354];
    SetTransferSlotEnabled(s, 1, 1, 0);
    *(MemberCallbackRecord *)(s + 0x28d64) = target_02204fa0[353];
    SetTransferSlotEnabled(s, 2, 1, 0);
    SetTransferWidgetAnimations(s, 3);
    if (reset)
      target_021a2bd8 = 0;
    ShowTransferModePanelLayout(s, 5);
    (*(Clear **)(s + 0x28c14))[1](s + 0x28c00, 0);
    CopyTilesWithDefault(s + 0x28bd8, 22, 32);
    if (entering) {
      target_021a2b90[1] = 0;
      target_021a2b90[2] = 0;
    }
  } else if (!reset)
    SetTransferWidgetAnimations(s, 0);
  if (entering || leaving)
    ConfigureTransferSceneLayers(s, 1);
  s[0x25f4] = !leaving;
  SetControlVisibility((u8 *)(((Button *)(s + 0x6e74)) + 11), show);
  SetControlVisibility((u8 *)(((Button *)(s + 0x6e74)) + 12), show);
  ResetTransferModeWidgets11To12(s);
  if (show) {
    int slot = 7;
    switch (target_021a2bd8) {
    case 0:
      slot = 11;
      break;
    case 1:
      slot = 12;
      break;
    }
    SetupTransferModePanelText(s, s + 0x6e74 + slot * 368);
  }
}
