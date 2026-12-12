/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenSelectedMenuPrompt_021f5de0 ov005_021f5de0_usa_OpenSelectedMenuPrompt
#define IsTransferReceiveModeActive target_021ea9f4
#define ShowTransferMenuPrompt target_021fcb2c
#define ConfigurePromptWindow_020386ec target_020386ec
#define PlaySoundEffect target_02005ba4
#define SetTransferPromptCallback target_021fc004
#define ConfigureTransferPrompt target_021fff34
#define StartTransferPromptAction target_021fc26c
#define RequestTransferChannelItem target_021ff748
#define QueueTransferChannelRequest target_021ff5e0
#define SelectTransferDialogSprites target_021fc8ec
#define CanShowTransferEntry target_021f0880
#define GetTransferMessageBuffer target_02202524
#define StartAlternateTransferPromptAction target_021fc350
#define SetMessageArg target_0200c250
#define ExpandTextMarkers target_0200c084
#define ShowTransferSelectionPreview target_021fae40
#define CloseTransferDialog target_021ff514
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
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

extern "C" void OpenSelectedMenuPrompt_021f5de0(u8 *s) {
  u8 *window = (IsTransferReceiveModeActive(s) ? s + 0x263c8 : s + 0x26258);
  ShowTransferMenuPrompt(s, GetMessageString(gMessageBank, 458878), window,
                  s + 0x28b4c);
  MemberCallbackRecord cb0 = target_02204fa0[445];
  cb0.encodedThisAdjustment -= 112;
  MemberCallbackRecord *pending = &cb0;
  ConfigurePromptWindow_020386ec(s, (IsTransferReceiveModeActive(s) ? s + 0x263c8 : s + 0x26258),
                  *pending);
  PlaySoundEffect(s + 0x4bb80, 38);
  MemberCallbackRecord cb1 = target_02204fa0[447];
  cb1.encodedThisAdjustment -= 112;
  SetTransferPromptCallback(s, 1, cb1);
  *(int *)(s + 0x2534) = 0;
}
