/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupPanelState_021dfdd8 ov014_021dfdd8_usa_SetupPanelState
#define gNoCallback target_020bfc00
#define ActivateButtonAndPlaySound target_02037bd4
#define SizePromptToText target_020388fc
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ConfigurePromptActions_02038290 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021e2c00[];
}
extern "C" void SetupPanelState_021dfdd8(u8 *editor, u8 *control) {
  ActivateButtonAndPlaySound(editor, control, 0, 1, 0);
  {
    MemberCallbackRecord selected = target_021e2c00[47];
    selected.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0x68e8) = selected;
  }
  SizePromptToText(editor, editor + 0x2604,
                  GetMessageString(gMessageBank, 1703942), 640, 1, 11, 12,
                  20);
  MemberCallbackRecord pos0;
  pos0 = target_021e2c00[46];
  pos0.encodedThisAdjustment -= 112;
  ConfigurePromptActions_02038290(editor, 0, pos0, gNoCallback, gNoCallback,
                  gNoCallback, gNoCallback);
}
