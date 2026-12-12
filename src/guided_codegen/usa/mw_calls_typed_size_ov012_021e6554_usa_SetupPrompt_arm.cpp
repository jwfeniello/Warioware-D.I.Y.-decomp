/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupPrompt_021e6554 ov012_021e6554_usa_SetupPrompt
#define gNoCallback target_020bfc00
#define SizePromptToText target_020388fc
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ConfigurePromptActions_02038290 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021ecd00[];
}
extern "C" void SetupPrompt_021e6554(u8 *editor) {
  SizePromptToText(editor, editor + 0x27e4,
                  GetMessageString(gMessageBank, 0xa0012), 608, 1, 11, 12,
                  20);
  MemberCallbackRecord pos0, pos1;
  pos1 = target_021ecd00[63];
  pos1.encodedThisAdjustment -= 112;
  pos0 = target_021ecd00[26];
  pos0.encodedThisAdjustment -= 112;
  ConfigurePromptActions_02038290(editor, 0, pos0, pos1, gNoCallback, gNoCallback,
                  gNoCallback);
}
