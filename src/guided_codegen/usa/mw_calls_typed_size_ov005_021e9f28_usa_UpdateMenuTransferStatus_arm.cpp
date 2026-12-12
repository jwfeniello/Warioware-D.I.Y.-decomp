/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMenuTransferStatus ov005_021e9f28_usa_UpdateMenuTransferStatus
#define StartTransferPromptAction target_021fc26c
#define ShowTransferMenuPrompt target_021fcb2c
#define ConfigurePromptWindow_020386ec target_020386ec
#define SelectTransferDialogSprites target_021fc8ec
#define ShowTransferSelectionPreview target_021fae40
#define QueueTransferChannelItem target_021ff694
#define UpdateTransferAndResetPosition target_021ea128
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ConfigureTransferPrompt target_021fff34
#define PlaySoundEffect target_02005ba4
#define RequestTransferChannelItem target_021ff748
#define QueueTransferChannelRequest target_021ff5e0
#define SetTransferPromptEnabled target_02201bec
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

extern "C" void UpdateMenuTransferStatus(u8 *s) {
  int status = *(int *)(s + 0x28e90);
  switch (status) {
  case 0:
    break;
  case 7: {
    ShowTransferSelectionPreview(s, 2, 1, 0);
    u8 *window = SelectTransferDialogSprites(s, 9);
    ShowTransferMenuPrompt(s, GetMessageString(gMessageBank, 0x70048), window,
                    s + 0x28b4c);
    MemberCallbackRecord cb = target_02204fa0[398];
    cb.encodedThisAdjustment -= 112;
    ConfigurePromptWindow_020386ec(s, window, cb);
    StartTransferPromptAction(s, target_02205c08);
    UpdateTransferAndResetPosition(s);
    break;
  }
  case 8:
  case 9: {
    int index = *(volatile int *)(s + 0x25b8);
    u8 *data = *(u8 **)(s + 0x39fa4);
    QueueTransferChannelItem(s, 0, index * 0x5b00 + data, 0x5b00);
    StartTransferPromptAction(s, target_02205c00);
    ShowTransferSelectionPreview(s, 2, 1, status == 9);
    *(int *)(s + 0x2614) = 0x5b00;
    s[0x261c] = 0;
    u8 *window = SelectTransferDialogSprites(s, 9);
    ShowTransferMenuPrompt(s, GetMessageString(gMessageBank, 0x70048), window,
                    s + 0x28b4c);
    MemberCallbackRecord cb = target_02204fa0[395];
    cb.encodedThisAdjustment -= 112;
    ConfigurePromptWindow_020386ec(s, window, cb);
    break;
  }
  default:
    s[0x28e8c] = 1;
    break;
  }
}
