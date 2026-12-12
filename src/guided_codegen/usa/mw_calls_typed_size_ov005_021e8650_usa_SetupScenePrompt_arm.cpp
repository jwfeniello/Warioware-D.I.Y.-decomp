/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupScenePrompt_021e8650 ov005_021e8650_usa_SetupScenePrompt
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
extern "C" void SetupScenePrompt_021e8650(u8 *editor) {
  ShowTransferMenuPrompt(editor, GetMessageString(gMessageBank, 458900),
                  editor + 0x28610, editor + 0x28b4c);
  MemberCallbackRecord pos0;
  pos0 = target_02204fa0[480];
  pos0.encodedThisAdjustment -= 112;
  ConfigurePromptActions_02038290(editor, editor + 0x28610, pos0, gNoCallback,
                  gNoCallback, gNoCallback, gNoCallback);
}
