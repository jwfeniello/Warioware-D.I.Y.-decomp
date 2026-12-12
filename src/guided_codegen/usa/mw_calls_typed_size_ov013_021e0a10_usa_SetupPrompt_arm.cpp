/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupPrompt_021e0a10 ov013_021e0a10_usa_SetupPrompt
#define SceneThunk_CallMember38Virtual08_021e3440 target_021e3440
#define ActivateButtonAndPlaySound target_02037bd4
#define SizePromptToText target_020388fc
#define GetMessageString target_0200c3cc
#define ConfigurePromptActions_02038290 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord SceneThunk_CallMember38Virtual08_021e3440[];
}
extern "C" void SetupPrompt_021e0a10(u8 *editor, u8 *control) {
  ActivateButtonAndPlaySound(editor, control, 0, 1, 0);
  SizePromptToText(editor, editor + 0x2514,
                  GetMessageString(target_021a2760, 0xc0000), 512, 1, 11, 12,
                  20);
  MemberCallbackRecord pos0;
  pos0 = SceneThunk_CallMember38Virtual08_021e3440[32];
  pos0.encodedThisAdjustment -= 112;
  ConfigurePromptActions_02038290(editor, 0, pos0, target_020bfc00, target_020bfc00,
                  target_020bfc00, target_020bfc00);
}
