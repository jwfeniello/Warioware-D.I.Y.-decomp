/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupScenePrompt_021f7ff0 ov005_021f7ff0_usa_SetupScenePrompt
#define gNoCallback target_020bfc00
#define ShowTransferMenuPrompt target_021fcb2c
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ConfigurePromptActions_02038290 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_02204fa0[];
void ShowTransferMenuPrompt(u8 *, int, u8 *, u8 *);
}
extern "C" void SetupScenePrompt_021f7ff0(u8 *editor) {
  ShowTransferMenuPrompt(editor, GetMessageString(gMessageBank, 458866),
                  editor + 0x28610, editor + 0x28b4c);
  MemberCallbackRecord pos0;
  pos0 = target_02204fa0[151];
  pos0.encodedThisAdjustment -= 112;
  ConfigurePromptActions_02038290(editor, 0, pos0, gNoCallback, gNoCallback,
                  gNoCallback, gNoCallback);
}
