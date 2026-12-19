/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferSlotEnabled target_0220185c
#define SetControlVisibility target_0200ea20
#define SetTransferModePanelVisibility target_021eb764
#define SetTransferPromptEnabled target_02201bec
#define SetTransferWidgetAnimations target_022025a8
#define ShowTransferModePanelLayout target_021fa784
#define DrawTransferModeTilemap target_021fb9c4
#define SetTransferPromptCallback target_021fc004
#define SetTransferDialogText target_021fc71c
#define SetTransferRowCallbacksAndPositions target_021febdc
#define ResetTransferWidgets10AtE3FC target_021fecd8
#define ResetTransferWidgets5At9B44 target_021fed1c
#define SetAnimationTotalDuration target_0200ac00
#define SelectTransferSlotButton target_021eccdc
#define ResetTransferWidgetsAndRefresh target_021ff318
#define ConfigureTransferPrompt target_021fff34
#define StartTransferPromptAction target_021fc26c
#define ShowTransferMenuPrompt target_021fcb2c
#define ShowPromptPlain target_020386ec
#define PlaySoundEffect target_02005ba4
#define RequestTransferChannelItem target_021ff748
#define QueueTransferChannelRequest target_021ff5e0
#define SelectTransferDialogSprites target_021fc8ec
#define HideTransferPanel target_02202e40
#define SetTransferSelectionPreview target_02201e48
#define MemCopyAsm target_020956d8
#define FocusTransferRecordEntry target_021ede64
#define JumpObjectMotionToEnd target_0200e360
#define SetSpriteAnimationIndex target_0200aa2c
#define HideTransferPanelControls4 target_02202574
#define QueueCanvasToVram target_01ff87cc
#define ConfigureTransferSceneLayers target_021fa5b0
#define ResetTransferModeWidgets11To12 target_021ebcf4
#define SetupTransferModePanelText target_021ebd38
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
/* NAMES END */
#include "generated/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_02204fa0[], target_02205fa0[], target_02205e38;
void ConfigureTransferPrompt(u8 *, int, int, MemberCallbackRecord),
    StartTransferPromptAction(u8 *, MemberCallbackRecord),
    ShowTransferMenuPrompt(u8 *, int, u8 *, u8 *),
    ShowPromptPlain(u8 *, u8 *, MemberCallbackRecord), PlaySoundEffect(u8 *, int),
    RequestTransferChannelItem(u8 *, u8), QueueTransferChannelRequest(u8 *, int, u8 *, int);
u8 *SelectTransferDialogSprites(u8 *, int);
}
extern "C" {
extern int target_021a2b80, target_021a2bd0, target_021a2bd8;
extern u8 *target_021a2b90, *target_021a2bb8;
void SetTransferPromptEnabled(u8 *, int, int), SetTransferSlotEnabled(u8 *, int, int, int),
    SetTransferWidgetAnimations(u8 *, int), ShowTransferModePanelLayout(u8 *, int),
    HideTransferPanel(u8 *), SetTransferSelectionPreview(u8 *, int, int, int),
    MemCopyAsm(u8 *, u8 *, int), SetControlVisibility(u8 *, int),
    FocusTransferRecordEntry(u8 *, u8 *), JumpObjectMotionToEnd(u8 *),
    target_021eda80(u8 *, int, int), SetSpriteAnimationIndex(u8 *, short),
    HideTransferPanelControls4(u8 *);
}
extern "C" {
void DrawTransferModeTilemap(u8 *), SetTransferPromptCallback(u8 *, int, MemberCallbackRecord),
    QueueCanvasToVram(u8 *, int, int), ConfigureTransferSceneLayers(u8 *, int),
    ResetTransferModeWidgets11To12(u8 *), SetupTransferModePanelText(u8 *, u8 *);
}

struct Receiver {};

typedef void (Receiver::*Callback)();
extern "C" {
extern Callback target_022059d0;
extern int target_021a2bc8, target_021a2b84;
void SetTransferDialogText(u8 *, int, int),
    SetTransferRowCallbacksAndPositions(u8 *, MemberCallbackRecord, MemberCallbackRecord, int),
    ResetTransferWidgets10AtE3FC(u8 *), ResetTransferWidgets5At9B44(u8 *),
    SetAnimationTotalDuration(u8 *), SelectTransferSlotButton(u8 *, u8 *),
    SetTransferModePanelVisibility(u8 *, int, int, int);
int ResetTransferWidgetsAndRefresh(u8 *, u8 *, int);
}

static inline Callback current(u8 *s) {
    return *(Callback *)(s + 0x2544);
}

extern "C" void ov005_021ec8f8_usa_SetTransferSlotPanelVisibility_v0(u8 *s, int show, int reset,
                                                                     int busy) {
    if (busy)
        return;
    if (show) {
        *(int *)(s + 0x28d50) = 6;
        DrawTransferModeTilemap(s);
        SetTransferPromptEnabled(s, 1, 1);
        MemberCallbackRecord cb = target_02204fa0[331];
        cb.encodedThisAdjustment -= 112;
        SetTransferPromptCallback(s, 1, cb);
        SetTransferDialogText(s, GetMessageString(gMessageBank, 0x70007), 0);
        *(MemberCallbackRecord *)(s + 0x28d5c) = target_02204fa0[330];
        SetTransferSlotEnabled(s, 1, 1, 0);
        *(MemberCallbackRecord *)(s + 0x28d64) = target_02204fa0[126];
        SetTransferSlotEnabled(s, 2, 1, 0);
        SetTransferWidgetAnimations(s, 5);
        if (reset) {
            target_021a2bc8 = -1;
            target_021a2b84 = -1;
        }
        ShowTransferModePanelLayout(s, 6);
        MemberCallbackRecord first, second;
        second = target_02204fa0[327];
        second.encodedThisAdjustment -= 112;
        first = target_02205fa0[103];
        first.encodedThisAdjustment -= 112;
        SetTransferRowCallbacksAndPositions(s, first, second, 0);
    }
    SetControlVisibility(s + 0x9a6c, show);
    SetControlVisibility(s + 0xe324, show);
    ResetTransferWidgets10AtE3FC(s);
    ResetTransferWidgets5At9B44(s);
    if (show) {
        int page = target_021a2bc8;
        int saved = target_021a2b84;
        target_021a2b84 = -1;
        target_021a2bc8 = -1;
        if (page < 0)
            page = 0;
        u8 *button = s + 0xe3fc + page * 368;
        if (ResetTransferWidgetsAndRefresh(s, button, 0))
            SetTransferSlotEnabled(s, 2, target_021a2b84 >= 0, 0);
        SetAnimationTotalDuration(button + 0xc8);
        if (!reset && saved >= 0 && target_021a2b84 != saved)
            SelectTransferSlotButton(s, s + 0x9b44 + saved * 368);
    }
    if (!show && !reset) {
        if (current(s) != target_022059d0) {
            SetTransferModePanelVisibility(s, 1, 0, 0);
            SetTransferModePanelVisibility(s, 0, 0, 0);
        }
    }
}
