/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferBrowserVisibility ov005_021f2860_usa_SetTransferBrowserVisibility
#define SetTransferSlotEnabled target_0220185c
#define SetControlVisibility target_0200ea20
#define SetTransferPromptEnabled target_02201bec
#define HideTransferPanel target_02202e40
#define SetTransferSelectionPreview target_02201e48
#define SetTransferPromptCallback target_021fc004
#define ConfigureTransferSceneLayers target_021fa5b0
#define DisableAllTransferSlots target_0220193c
#define SetTransferBrowserControlsVisibility target_021f46a4
#define ConfigureTransferPrompt target_021fff34
#define StartTransferPromptAction target_021fc26c
#define ShowTransferMenuPrompt target_021fcb2c
#define ConfigurePromptWindow_020386ec target_020386ec
#define PlaySoundEffect target_02005ba4
#define RequestTransferChannelItem target_021ff748
#define QueueTransferChannelRequest target_021ff5e0
#define SelectTransferDialogSprites target_021fc8ec
#define SetTransferWidgetAnimations target_022025a8
#define ShowTransferModePanelLayout target_021fa784
#define MemCopyAsm target_020956d8
#define FocusTransferRecordEntry target_021ede64
#define SeekControlAnimationToEnd target_0200e360
#define SetSpriteAnimationIndex target_0200aa2c
#define HideTransferPanelControls4 target_02202574
#define DrawTransferModeTilemap target_021fb9c4
#define CopyTilesWithDefault target_01ff87cc
#define ResetTransferModeWidgets11To12 target_021ebcf4
#define SetupTransferModePanelText target_021ebd38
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
extern "C" {
extern u8 target_020c94f4[];
void DisableAllTransferSlots(u8 *), SetTransferBrowserControlsVisibility(u8 *),
    target_021f478c(u8 *, int, int), target_021f3d1c(u8 *, int, int, int);
}
static inline void resetBrowserFields() {
  target_021a2b90[0x1d90] = 0;
  target_021a2b90[0x1d92] = 0;
  target_021a2b90[0x1d93] = 0;
  *(int *)(target_021a2b90 + 0x1da4) = 0;
}

extern "C" void SetTransferBrowserVisibility(u8 *s, int show,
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
  target_021a2b90[0x1d90] = 0;
  target_021a2b90[0x1d92] = 0;
  target_021a2b90[0x1d93] = 0;
  *(int *)(target_021a2b90 + 0x1da4) = 0;
  if (show) {
    SetTransferPromptEnabled(s, 1, 1);
    MemberCallbackRecord cb = target_02204fa0[211];
    cb.encodedThisAdjustment -= 112;
    SetTransferPromptCallback(s, 1, cb);
    DisableAllTransferSlots(s);
    *(MemberCallbackRecord *)(s + 167372) = target_02204fa0[213];
    SetTransferSlotEnabled(s, 15, 1, 0);
    *(MemberCallbackRecord *)(s + 167380) = target_02204fa0[214];
    SetTransferSlotEnabled(s, 16, 1, 0);
    *(MemberCallbackRecord *)(s + 167388) = target_02204fa0[305];
    SetTransferSlotEnabled(s, 17, 1, 0);
    SetTransferSlotEnabled(s, 15, 1, 1);
    SetTransferSlotEnabled(s, 16, 0, 1);
    SetTransferSlotEnabled(s, 17, 0, 1);
    if (reset) {
      *(int *)(target_021a2b90 + 0xf64) = 0;
      if (*(int *)(target_021a2b90 + 0x15c8))
        *(int *)(target_021a2b90 + 0xf64) = 0;
      else if (*(int *)(target_021a2b90 + 0x1680))
        *(int *)(target_021a2b90 + 0xf64) = 1;
      else if (*(int *)(target_021a2b90 + 0x1738))
        *(int *)(target_021a2b90 + 0xf64) = 2;
      int count = *(int *)(target_021a2b90 + 0x1738);
      *(int *)(target_021a2b90 + 0xf94) = count > 0 ? count - 1 : 0;
      ConfigureTransferSceneLayers(s, 1);
    }
  }
  SetTransferBrowserControlsVisibility(s);
  if (leaving) {
    SetTransferSelectionPreview(s, 0, 0, 0);
    *(int *)(target_020c94f4 + 0xc8) = 0;
    *(int *)(target_020c94f4 + 0xd0) = 0;
  }
  if (entering || leaving)
    HideTransferPanel(s);
  SetControlVisibility(s + 0x11af4, !leaving);
  SetControlVisibility(s + 0x13e4c, !leaving);
  SetControlVisibility(s + 0x144e4, !leaving);
  if (show) {
    *(int *)(s + 0x255c) = 0;
    s[0x25dc] = 1;
    target_021f478c(s, 0, 0);
    int tab = *(int *)(target_021a2b90 + 0xf64);
    *(int *)(target_021a2b90 + 0xf64) = 3;
    target_021f3d1c(s, tab, !reset, 0);
  }
}
