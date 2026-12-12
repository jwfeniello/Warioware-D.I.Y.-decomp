/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupPanelState_021e0200 ov014_021e0200_usa_SetupPanelState
#define gNoCallback target_020bfc00
#define SizePromptToText target_020388fc
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ConfigurePromptActions_02038290 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021e2c00[];
}
extern "C" void SetupPanelState_021e0200(u8 *editor) {
  {
    MemberCallbackRecord selected = target_021e2c00[40];
    selected.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0x68e8) = selected;
  }
  SizePromptToText(editor, editor + 0x2604,
                  GetMessageString(gMessageBank, 1703942), 640, 1, 11, 12,
                  20);
  MemberCallbackRecord pos0, pos1;
  pos1 = target_021e2c00[13];
  pos1.encodedThisAdjustment -= 112;
  pos0 = target_021e2c00[17];
  pos0.encodedThisAdjustment -= 112;
  ConfigurePromptActions_02038290(editor, 0, pos0, pos1, gNoCallback, gNoCallback,
                  gNoCallback);
}
