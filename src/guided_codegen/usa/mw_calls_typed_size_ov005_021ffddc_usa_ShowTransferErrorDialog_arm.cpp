/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTransferErrorDialog ov005_021ffddc_usa_ShowTransferErrorDialog
#define ShowTransferMenuPrompt target_021fcb2c
#define CloseTransferDialog target_021ff514
#define PlaySoundEffectAlt target_02005bb0
#define ShowTransferErrorIndicator target_021fb020
#define GetTransferChannelStatus target_021ff998
#define ConfigureTransferPrompt target_021fff34
#define StartTransferPromptAction target_021fc26c
#define ConfigurePromptWindow_020386ec target_020386ec
#define PlaySoundEffect target_02005ba4
#define RequestTransferChannelItem target_021ff748
#define QueueTransferChannelRequest target_021ff5e0
#define SelectTransferDialogSprites target_021fc8ec
#define ShowMenuTransferMessage target_021e7218
#define OpenMenuTransferPrompt target_021e7ab0
#define SetMessageArg target_0200c250
#define ExpandTextMarkers target_0200c084
#define ReadTransferSelectionAndReply target_021e5a34
#define GetTransferMessageBuffer target_02202524
#define IsTransferReceiveModeActive target_021ea9f4
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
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
extern MemberCallbackRecord target_02205120;
void ShowMenuTransferMessage(u8 *), OpenMenuTransferPrompt(u8 *),
    SetMessageArg(u8 *, int, int), ExpandTextMarkers(u8 *, int),
    CloseTransferDialog(u8 *, int), PlaySoundEffectAlt(u8 *, int),
    ShowTransferErrorIndicator(u8 *);
int ReadTransferSelectionAndReply(u8 *, int), GetTransferMessageBuffer(u8 *, int),
    IsTransferReceiveModeActive(u8 *), GetTransferChannelStatus(u8 *);
}

extern "C" void ShowTransferErrorDialog(u8 *s) {
  int msg = GetTransferChannelStatus(s);
  if (msg < 0)
    msg = 0x7007b;
  ShowTransferMenuPrompt(s, GetMessageString(gMessageBank, msg), s + 0x28610,
                  s + 0x28b60);
  MemberCallbackRecord cb = target_02204fa0[15];
  cb.encodedThisAdjustment -= 112;
  ConfigurePromptWindow_02038514(s, cb, gNoCallback);
  CloseTransferDialog(s, 1);
  PlaySoundEffectAlt(s + 0x4bb80, 15);
  ShowTransferErrorIndicator(s);
  s[0x28e8d] = 1;
}
