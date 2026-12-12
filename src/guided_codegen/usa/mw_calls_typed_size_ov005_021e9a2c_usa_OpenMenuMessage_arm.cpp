/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenMenuMessage_021e9a2c ov005_021e9a2c_usa_OpenMenuMessage
#define ConfigureTransferPrompt target_021fff34
#define StartTransferPromptAction target_021fc26c
#define ShowTransferMenuPrompt target_021fcb2c
#define ConfigurePromptWindow_020386ec target_020386ec
#define ShowTransferSelectionPreview target_021fae40
#define SelectTransferDialogSprites target_021fc8ec
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_02204fa0[], target_02205c58;
void ConfigureTransferPrompt(u8 *, int, int, MemberCallbackRecord),
    StartTransferPromptAction(u8 *, MemberCallbackRecord),
    ShowTransferMenuPrompt(u8 *, int, u8 *, u8 *),
    ConfigurePromptWindow_020386ec(u8 *, u8 *, MemberCallbackRecord),
    ShowTransferSelectionPreview(u8 *, int, int, int);
u8 *SelectTransferDialogSprites(u8 *, int);
}

extern "C" void OpenMenuMessage_021e9a2c(u8 *s) {
  ShowTransferSelectionPreview(s, 2, 0, 0);
  s[0x261c] = 0;
  ConfigureTransferPrompt(s, 1, 1, target_02204fa0[408]);
  StartTransferPromptAction(s, target_02205c58);
  u8 *window = SelectTransferDialogSprites(s, 4);
  ShowTransferMenuPrompt(s, GetMessageString(gMessageBank, 458824), window,
                  s + 0x28b4c);
  MemberCallbackRecord cb = target_02204fa0[406];
  cb.encodedThisAdjustment -= 112;
  ConfigurePromptWindow_020386ec(s, window, cb);
}
