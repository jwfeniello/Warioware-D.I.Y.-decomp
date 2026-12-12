/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneControls_021fe434 ov005_021fe434_usa_UpdateSceneControls
#define ShowTransferMenuPrompt target_021fcb2c
#define ResetTransferPromptState target_021ff934
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ConfigurePromptWindow_02038514 target_02038514
#define gNoCallback target_020bfc00
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_02205fa0[];
void ShowTransferMenuPrompt(u8 *, int, u8 *, u8 *);
void ResetTransferPromptState(u8 *);
}
extern "C" void UpdateSceneControls_021fe434(u8 *editor) {
  ResetTransferPromptState(editor);
  int result24 = GetMessageString(gMessageBank, 458821);
  ShowTransferMenuPrompt(editor, result24, editor + 0x28610, editor + 0x28b60);
  MemberCallbackRecord callback0;
  callback0 = target_02205fa0[132];
  callback0.encodedThisAdjustment -= 112;
  ConfigurePromptWindow_02038514(editor, callback0, gNoCallback);
}
