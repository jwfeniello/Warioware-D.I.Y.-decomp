/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenMenuModePrompt ov005_021e648c_usa_OpenMenuModePrompt
#define ShowTransferMenuPrompt target_021fcb2c
#define ConfigurePromptWindow_020386ec target_020386ec
#define SelectTransferDialogSprites target_021fc8ec
#define PlaySoundEffect target_02005ba4
#define RequestTransferChannelItem target_021ff748
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ConfigureTransferPrompt target_021fff34
#define StartTransferPromptAction target_021fc26c
#define QueueTransferChannelRequest target_021ff5e0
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

extern "C" void OpenMenuModePrompt(u8 *s) {
  s[0x264c] |= 128;
  if (s[0x25aa]) {
    u8 *window = SelectTransferDialogSprites(s, 2);
    ShowTransferMenuPrompt(s, GetMessageString(gMessageBank, 0x70048), window,
                    s + 0x28b4c);
    MemberCallbackRecord cb = target_02205fa0[5];
    cb.encodedThisAdjustment -= 112;
    ConfigurePromptWindow_020386ec(s, window, cb);
    s[0x25b4] = 0;
  } else {
    u8 *window = SelectTransferDialogSprites(s, 1);
    ShowTransferMenuPrompt(s, GetMessageString(gMessageBank, 0x7008b), window,
                    s + 0x28b4c);
    MemberCallbackRecord cb = target_02205fa0[4];
    cb.encodedThisAdjustment -= 112;
    ConfigurePromptWindow_020386ec(s, window, cb);
    PlaySoundEffect(s + 0x4bb80, 38);
  }
  RequestTransferChannelItem(s, s[0x25aa] ? 1 : 2);
  s[0x25ad] = 1;
  s[0x25ae] = 0;
  *(int *)(s + 0x2534) = 0;
}
