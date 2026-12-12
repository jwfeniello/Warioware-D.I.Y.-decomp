/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupPrompt_021e1534 ov008_021e1534_usa_SetupPrompt
#define gNoCallback target_020bfc00
#define ActivateButtonAndPlaySound target_02037bd4
#define SizePromptToText target_020388fc
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ConfigurePromptActions_02038290 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021a2c34[];
extern MemberCallbackRecord target_021e5540[];
}
extern "C" void SetupPrompt_021e1534(u8 *editor, u8 *control) {
  ActivateButtonAndPlaySound(editor, control, 0, 1, 0);
  SizePromptToText(editor, editor + 0x2262c,
                  GetMessageString(gMessageBank,
                                  ((*(int *)(target_021a2c34) + 5) + 196608)),
                  640, 1, 11, 12, 20);
  MemberCallbackRecord pos0;
  pos0 = target_021e5540[33];
  pos0.encodedThisAdjustment -= 112;
  ConfigurePromptActions_02038290(editor, 0, pos0, gNoCallback, gNoCallback,
                  gNoCallback, gNoCallback);
}
