/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupPrompt_021e10ac ov013_021e10ac_usa_SetupPrompt
#define gNoCallback target_020bfc00
#define SizePromptToText target_020388fc
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ConfigurePromptActions_02038290 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021e3440[];
}
extern "C" void SetupPrompt_021e10ac(u8 *editor) {
  SizePromptToText(editor, editor + 0x2500,
                  GetMessageString(gMessageBank, 0xc0001), 512, 1, 11, 12,
                  20);
  MemberCallbackRecord pos0;
  pos0 = target_021e3440[28];
  pos0.encodedThisAdjustment -= 112;
  ConfigurePromptActions_02038290(editor, 0, pos0, gNoCallback, gNoCallback,
                  gNoCallback, gNoCallback);
}
