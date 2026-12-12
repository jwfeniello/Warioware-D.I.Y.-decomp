/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenTransferStatusPrompt ov005_021fe694_usa_OpenTransferStatusPrompt
#define IsTransferReceiveModeActive target_021ea9f4
#define ConfigureTransferPrompt target_021fff34
#define StartTransferPromptAction target_021fc26c
#define ShowTransferMenuPrompt target_021fcb2c
#define ConfigurePromptWindow_020386ec target_020386ec
#define RequestTransferChannelItem target_021ff748
#define PlaySoundEffect target_02005ba4
#define QueueTransferChannelRequest target_021ff5e0
#define SelectTransferDialogSprites target_021fc8ec
#define ShowMenuTransferMessage target_021e7218
#define OpenMenuTransferPrompt target_021e7ab0
#define SetMessageArg target_0200c250
#define ExpandTextMarkers target_0200c084
#define CloseTransferDialog target_021ff514
#define PlaySoundEffectAlt target_02005bb0
#define ShowTransferErrorIndicator target_021fb020
#define ReadTransferSelectionAndReply target_021e5a34
#define GetTransferMessageBuffer target_02202524
#define GetTransferChannelStatus target_021ff998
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
extern MemberCallbackRecord target_02205120;
void ShowMenuTransferMessage(u8 *), OpenMenuTransferPrompt(u8 *),
    SetMessageArg(u8 *, int, int), ExpandTextMarkers(u8 *, int),
    CloseTransferDialog(u8 *, int), PlaySoundEffectAlt(u8 *, int),
    ShowTransferErrorIndicator(u8 *);
int ReadTransferSelectionAndReply(u8 *, int), GetTransferMessageBuffer(u8 *, int),
    IsTransferReceiveModeActive(u8 *), GetTransferChannelStatus(u8 *);
}

extern "C" void OpenTransferStatusPrompt(u8 *s) {
  StartTransferPromptAction(s, target_02205120);
  ConfigureTransferPrompt(s, 1, 1, target_02204fa0[3]);
  RequestTransferChannelItem(s, 4);
  u8 *window = IsTransferReceiveModeActive(s) ? s + 0x263c8 : s + 0x26258;
  ShowTransferMenuPrompt(s, GetMessageString(gMessageBank, 0x70093), window,
                  s + 0x28b4c);
  MemberCallbackRecord cb = target_02204fa0[46];
  cb.encodedThisAdjustment -= 112;
  MemberCallbackRecord *const pending = &cb;
  window = IsTransferReceiveModeActive(s) ? s + 0x263c8 : s + 0x26258;
  ConfigurePromptWindow_020386ec(s, window, *pending);
}
