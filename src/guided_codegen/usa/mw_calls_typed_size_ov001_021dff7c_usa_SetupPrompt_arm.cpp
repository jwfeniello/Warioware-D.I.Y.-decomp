/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupPrompt_021dff7c ov001_021dff7c_usa_SetupPrompt
#define SizePromptToText target_020388fc
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ConfigurePromptWindow_02038514 target_02038514
#define gNoCallback target_020bfc00
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021e0580[];
}
extern "C" void SetupPrompt_021dff7c(u8 *editor) {
  SizePromptToText(editor, editor + 0x2618,
                  GetMessageString(gMessageBank, 0x10007), 512, 1, 11, 12,
                  20);
  MemberCallbackRecord pos0;
  pos0 = target_021e0580[20];
  pos0.encodedThisAdjustment -= 112;
  ConfigurePromptWindow_02038514(editor, pos0, gNoCallback);
}
