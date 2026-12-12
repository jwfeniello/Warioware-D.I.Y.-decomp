/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupPrompt_021e1470 ov013_021e1470_usa_SetupPrompt
#define SceneThunk_CallMember38Virtual08_021e3440 target_021e3440
#define SizePromptToText target_020388fc
#define GetMessageString target_0200c3cc
#define ConfigurePromptActions_02038290 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord SceneThunk_CallMember38Virtual08_021e3440[];
}
extern "C" void SetupPrompt_021e1470(u8 *editor) {
  SizePromptToText(editor, editor + 0x2500,
                  GetMessageString(target_021a2760, 0xc0003), 512, 1, 11, 12,
                  20);
  MemberCallbackRecord pos0, pos1;
  pos1 = SceneThunk_CallMember38Virtual08_021e3440[1];
  pos1.encodedThisAdjustment -= 112;
  pos0 = SceneThunk_CallMember38Virtual08_021e3440[7];
  pos0.encodedThisAdjustment -= 112;
  ConfigurePromptActions_02038290(editor, 0, pos0, pos1, target_020bfc00, target_020bfc00,
                  target_020bfc00);
}
