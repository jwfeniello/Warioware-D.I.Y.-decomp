/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenMenuTransferPrompt ov005_021e7ab0_usa_OpenMenuTransferPrompt
#define ConfigureTransferPrompt target_021fff34
#define StartTransferPromptAction target_021fc26c
#define ShowTransferMenuPrompt target_021fcb2c
#define ConfigurePromptWindow_020386ec target_020386ec
#define SelectTransferDialogSprites target_021fc8ec
#define SetTransferPromptEnabled target_02201bec
#define QueueTransferChannelItem target_021ff694
#define ShowTransferSelectionPreview target_021fae40
#define PlaySoundEffect target_02005ba4
#define RequestTransferChannelItem target_021ff748
#define QueueTransferChannelRequest target_021ff5e0
#define UpdateTransferAndResetPosition target_021ea128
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
extern MemberCallbackRecord target_02205e98, target_02205c00, target_02205c08;
void SetTransferPromptEnabled(u8 *, int, int), QueueTransferChannelItem(u8 *, int, u8 *, int),
    ShowTransferSelectionPreview(u8 *, int, int, int), UpdateTransferAndResetPosition(u8 *);
}

extern "C" void OpenMenuTransferPrompt(u8 *s) {
  SetTransferPromptEnabled(s, 1, 0);
  u8 *window = SelectTransferDialogSprites(s, 7);
  ShowTransferMenuPrompt(s, GetMessageString(gMessageBank, 0x70048), window,
                  s + 0x28b4c);
  MemberCallbackRecord cb = target_02204fa0[437];
  cb.encodedThisAdjustment -= 112;
  ConfigurePromptWindow_020386ec(s, window, cb);
  QueueTransferChannelItem(s, 0, s + 0x25b8, 4);
  ShowTransferSelectionPreview(s, s[0x25a1] ? 5 : 6, 0, 0);
  s[0x261c] = 0;
  StartTransferPromptAction(s, target_02205e98);
  ConfigureTransferPrompt(s, 1, 1, target_02204fa0[478]);
}
