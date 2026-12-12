/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTransferSlotMessage ov005_021e6f8c_usa_ShowTransferSlotMessage
#define gMessageBank target_021a2760
#define CheckTransferSecondaryDoneAndFlag target_021fffd8
#define GetMessageString target_0200c3cc
#define RestoreTransferState target_021e6ec4
#define HideTransferPromptControls target_020387d4
#define SetTransferDialogText target_021fc71c
#define ReadTransferSelectionAndReply target_021e5a34
#define CheckTransferDoneAndFlag target_021fffb4
#define ShowTransferSelectionPreview target_021fae40
#define QueueTransferChannelItem target_021ff694
#define SelectTransferDialogSprites target_021fc8ec
#define ShowControlWithParams target_02012198
#define SetTransferPanelCallback target_021fbcd8
#define ShowTransferSelectionDialog_021ea6ac target_021ea6ac
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_02205fa0[];
u8 ReadTransferSelectionAndReply(u8 *, int);
}
extern "C" {
extern MemberCallbackRecord target_02204fa0[], target_02205490;
extern u8 gMessageBank[];
int CheckTransferSecondaryDoneAndFlag(u8 *), CheckTransferDoneAndFlag(u8 *), GetMessageString(u8 *, int);
void RestoreTransferState(u8 *), ShowTransferSelectionPreview(u8 *, int, int, int),
    QueueTransferChannelItem(u8 *, int, u8 *, int), SelectTransferDialogSprites(u8 *, int),
    HideTransferPromptControls(u8 *), SetTransferDialogText(u8 *, int, int),
    ShowControlWithParams(u8 *, int, int, int, int),
    SetTransferPanelCallback(u8 *, MemberCallbackRecord, int),
    ShowTransferSelectionDialog_021ea6ac(u8 *, u8 *);
}

extern "C" void ShowTransferSlotMessage(u8 *s) {
  (*(int *)(s + 0x2618)) = *(int *)((*(u8 **)(s + 0x28e7c)) + 0x64);
  if (!CheckTransferSecondaryDoneAndFlag(s) && *(int *)((*(u8 **)(s + 0x28e7c)) + 0x5c) == 3) {
    RestoreTransferState(s);
    (*(MemberCallbackRecord *)(s + 0x2588)) = target_02204fa0[501];
    MemberCallbackRecord cb = target_02204fa0[500];
    cb.encodedThisAdjustment -= 112;
    (*(MemberCallbackRecord *)(s + 0x158)) = cb;
    HideTransferPromptControls(s);
    SetTransferDialogText(
        s, GetMessageString(gMessageBank, s[0x25aa] ? 0x7000d : 0x7000e), 0);
  }
}
