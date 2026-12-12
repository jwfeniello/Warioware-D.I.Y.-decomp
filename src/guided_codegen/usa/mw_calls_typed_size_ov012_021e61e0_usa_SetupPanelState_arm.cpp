/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupPanelState_021e61e0 ov012_021e61e0_usa_SetupPanelState
#define gNoCallback target_020bfc00
#define gEditLock target_021a2c24
#define SizePromptToText target_020388fc
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ConfigurePromptActions_02038290 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 gEditLock[];
extern MemberCallbackRecord target_021ecd00[];
}
extern "C" void SetupPanelState_021e61e0(u8 *editor) {
  SizePromptToText(
      editor, editor + 0x27e4,
      GetMessageString(gMessageBank,
                      (*(int *)(gEditLock) == 1 ? 655379 : 655377)),
      608, 1, 11, 12, 20);
  MemberCallbackRecord pos0;
  pos0 = target_021ecd00[30];
  pos0.encodedThisAdjustment -= 112;
  ConfigurePromptActions_02038290(editor, 0, pos0, gNoCallback, gNoCallback,
                  gNoCallback, gNoCallback);
}
