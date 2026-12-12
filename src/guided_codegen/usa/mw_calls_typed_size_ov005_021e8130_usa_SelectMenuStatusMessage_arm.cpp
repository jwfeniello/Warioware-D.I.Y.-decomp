/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectMenuStatusMessage ov005_021e8130_usa_SelectMenuStatusMessage
#define ConfigureTransferPrompt target_021fff34
#define StartTransferPromptAction target_021fc26c
#define ShowTransferMenuPrompt target_021fcb2c
#define ConfigurePromptWindow_020386ec target_020386ec
#define QueueTransferChannelRequest target_021ff5e0
#define SelectTransferDialogSprites target_021fc8ec
#define PlaySoundEffect target_02005ba4
#define RequestTransferChannelItem target_021ff748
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

extern "C" void SelectMenuStatusMessage(u8 *s) {
  StartTransferPromptAction(s, target_02205e38);
  ConfigureTransferPrompt(s, 1, 1, target_02204fa0[466]);
  QueueTransferChannelRequest(s, 0, s + 0x25c4, 4);
  u8 *window = SelectTransferDialogSprites(s, 8);
  ShowTransferMenuPrompt(
      s, GetMessageString(gMessageBank, s[0x25b5] ? 0x7008d : 0x7008e),
      window, s + 0x28b4c);
  MemberCallbackRecord cb = target_02204fa0[465];
  cb.encodedThisAdjustment -= 112;
  ConfigurePromptWindow_020386ec(s, window, cb);
}
