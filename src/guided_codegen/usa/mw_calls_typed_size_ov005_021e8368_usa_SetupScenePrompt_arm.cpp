/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupScenePrompt_021e8368 ov005_021e8368_usa_SetupScenePrompt
#define ShowTransferMenuPrompt target_021fcb2c
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ConfigurePromptWindow_02038514 target_02038514
#define gNoCallback target_020bfc00
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_02204fa0[];
void ShowTransferMenuPrompt(u8 *, int, u8 *, u8 *);
}
extern "C" void SetupScenePrompt_021e8368(u8 *editor) {
  ShowTransferMenuPrompt(
      editor,
      GetMessageString(gMessageBank,
                      (*(int *)(editor + 0x25c4) != 0 ? 458826 : 458825)),
      editor + 0x28610, editor + 0x28b4c);
  MemberCallbackRecord pos0;
  pos0 = target_02204fa0[456];
  pos0.encodedThisAdjustment -= 112;
  ConfigurePromptWindow_02038514(editor, pos0, gNoCallback);
}
