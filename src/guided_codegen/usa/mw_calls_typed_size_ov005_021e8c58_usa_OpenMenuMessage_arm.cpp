/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenMenuMessage_021e8c58 ov005_021e8c58_usa_OpenMenuMessage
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
extern MemberCallbackRecord target_02205fa0[], target_02206350;
void ConfigureTransferPrompt(u8 *, int, int, MemberCallbackRecord),
    StartTransferPromptAction(u8 *, MemberCallbackRecord),
    ShowTransferMenuPrompt(u8 *, int, u8 *, u8 *),
    ConfigurePromptWindow_020386ec(u8 *, u8 *, MemberCallbackRecord),
    ShowTransferSelectionPreview(u8 *, int, int, int);
u8 *SelectTransferDialogSprites(u8 *, int);
}

extern "C" void OpenMenuMessage_021e8c58(u8 *s) {
  ConfigureTransferPrompt(s, 1, 1, target_02205fa0[117]);
  StartTransferPromptAction(s, target_02206350);
  u8 *window = SelectTransferDialogSprites(s, 10);
  ShowTransferMenuPrompt(s, GetMessageString(gMessageBank, 458824), window,
                  s + 0x28b4c);
  MemberCallbackRecord cb = target_02205fa0[126];
  cb.encodedThisAdjustment -= 112;
  ConfigurePromptWindow_020386ec(s, window, cb);
  ShowTransferSelectionPreview(s, 7, 0, 0);
  s[0x261c] = 0;
}
