/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupPrompt_021e0ac8 ov015_021e0ac8_usa_SetupPrompt
#define gNoCallback target_020bfc00
#define SizePromptToText target_020388fc
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ConfigurePromptActions_02038290 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021e3040[];
}
extern "C" void SetupPrompt_021e0ac8(u8 *editor) {
  SizePromptToText(editor, editor + 0x12548,
                  GetMessageString(gMessageBank, 0x340002), 512, 1, 11, 12,
                  20);
  MemberCallbackRecord pos0, pos1;
  pos1 = target_021e3040[28];
  pos1.encodedThisAdjustment -= 112;
  pos0 = target_021e3040[8];
  pos0.encodedThisAdjustment -= 112;
  ConfigurePromptActions_02038290(editor, 0, pos0, pos1, gNoCallback, gNoCallback,
                  gNoCallback);
}
