/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSelectedEntryMessage ov005_021f22c0_usa_ShowSelectedEntryMessage
#define ShowTransferMenuPrompt target_021fcb2c
#define ConfigurePromptWindow_020386ec target_020386ec
#define SelectTransferDialogSprites target_021fc8ec
#define CanShowTransferEntry target_021f0880
#define GetTransferMessageBuffer target_02202524
#define StartAlternateTransferPromptAction target_021fc350
#define SetMessageArg target_0200c250
#define ExpandTextMarkers target_0200c084
#define ShowTransferSelectionPreview target_021fae40
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ConfigureTransferPrompt target_021fff34
#define StartTransferPromptAction target_021fc26c
#define PlaySoundEffect target_02005ba4
#define RequestTransferChannelItem target_021ff748
#define QueueTransferChannelRequest target_021ff5e0
#define IsTransferReceiveModeActive target_021ea9f4
#define CloseTransferDialog target_021ff514
#define SetTransferPromptCallback target_021fc004
#define ConfigurePromptWindow_02038514 target_02038514
#define gNoCallback target_020bfc00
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
extern MemberCallbackRecord target_02205690;
int CanShowTransferEntry(u8 *), GetTransferMessageBuffer(u8 *, int), IsTransferReceiveModeActive(u8 *);
void StartAlternateTransferPromptAction(u8 *, MemberCallbackRecord),
    SetMessageArg(u8 *, int, int), ExpandTextMarkers(u8 *, int),
    ShowTransferSelectionPreview(u8 *, int, int, int), CloseTransferDialog(u8 *, int),
    SetTransferPromptCallback(u8 *, int, MemberCallbackRecord);
}

extern "C" void ShowSelectedEntryMessage(u8 *s) {
  if (!CanShowTransferEntry(s)) {
    ShowTransferMenuPrompt(s, GetMessageString(gMessageBank, 0x70082), s + 0x28610,
                    s + 0x28b60);
    MemberCallbackRecord cb0 = target_02204fa0[223];
    cb0.encodedThisAdjustment -= 112;
    ConfigurePromptWindow_02038514(s, cb0, gNoCallback);
  } else {
    StartAlternateTransferPromptAction(s, target_02205690);
    SetMessageArg(s + 0x28cc8, 11, GetTransferMessageBuffer(s, *(int *)(s + 0x25cc)));
    u8 *window = SelectTransferDialogSprites(s, 5);
    ExpandTextMarkers(s + 0x28cc8, GetMessageString(gMessageBank, 0x7007f));
    ShowTransferMenuPrompt(s, *(int *)(s + 0x28ccc), window, s + 0x28b4c);
    MemberCallbackRecord cb1 = target_02204fa0[202];
    cb1.encodedThisAdjustment -= 112;
    ConfigurePromptWindow_020386ec(s, window, cb1);
    ShowTransferSelectionPreview(s, 4, 0, 0);
  }
}
