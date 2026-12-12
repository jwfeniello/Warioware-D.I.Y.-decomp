/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupPrompt_021dfe04 ov015_021dfe04_usa_SetupPrompt
#define gNoCallback target_020bfc00
#define ActivateButtonAndPlaySound target_02037bd4
#define SizePromptToText target_020388fc
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ConfigurePromptActions_02038290 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021e3040[];
}
extern "C" void SetupPrompt_021dfe04(u8 *editor, u8 *control) {
  ActivateButtonAndPlaySound(editor, control, 0, 1, 0);
  SizePromptToText(editor, editor + 0x12548,
                  GetMessageString(gMessageBank, 0x340003), 512, 1, 11, 12,
                  20);
  MemberCallbackRecord pos0;
  pos0 = target_021e3040[14];
  pos0.encodedThisAdjustment -= 112;
  ConfigurePromptActions_02038290(editor, 0, pos0, gNoCallback, gNoCallback,
                  gNoCallback, gNoCallback);
}
