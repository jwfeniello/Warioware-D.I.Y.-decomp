/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenTransferSelectionPanel ov005_021ea204_usa_OpenTransferSelectionPanel
#define ShowControlWithParams target_02012198
#define SetTransferPanelCallback target_021fbcd8
#define ShowTransferSelectionDialog_021ea6ac target_021ea6ac
#define ReadTransferSelectionAndReply target_021e5a34
#define gMessageBank target_021a2760
#define CheckTransferSecondaryDoneAndFlag target_021fffd8
#define CheckTransferDoneAndFlag target_021fffb4
#define GetMessageString target_0200c3cc
#define RestoreTransferState target_021e6ec4
#define ShowTransferSelectionPreview target_021fae40
#define QueueTransferChannelItem target_021ff694
#define SelectTransferDialogSprites target_021fc8ec
#define HideTransferPromptControls target_020387d4
#define SetTransferDialogText target_021fc71c
#define gNoCallback target_020bfc00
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

struct Panel {
  u8 body[0xcf0];
};
struct Scene {
  u8 pad[0x6e74];
  Panel panels[3];
};

extern "C" void OpenTransferSelectionPanel(u8 *s) {
  (*(int *)(s + 0x25e4)) = 2;
  (*(int *)(s + 0x25ec)) = 2;
  (*(int *)(s + 0x28868)) = 48;
  ShowControlWithParams(s + 0x287a0, 1, 16, 1, 0);
  (*(MemberCallbackRecord *)(s + 0x28854)) = gNoCallback;
  (*(int *)(s + 0x28d14)) = 3;
  (*(int *)(s + 0x28d18)) = 25;
  SetTransferPanelCallback(s, target_02205490, 0);
  (*(int *)(s + 0x25ec)) = 2;
  Panel *p = ((Scene *)s)->panels;
  ShowTransferSelectionDialog_021ea6ac(s, (u8 *)&p[1]);
}
