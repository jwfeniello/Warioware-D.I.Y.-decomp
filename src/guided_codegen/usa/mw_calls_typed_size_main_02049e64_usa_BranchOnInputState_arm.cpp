/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BranchOnInputState main_02049e64_usa_BranchOnInputState
#define gTouchInput target_020c97d8
#define GetInputStateByte810 target_020059d8
#define GetInputStateByte811 target_020059e0
#define GetTouchPosition target_020059b4
#define ReadScriptBoolean target_0204c52c
#define JumpToScriptLabel target_02034f04
#define gTutorialScript target_021cc990
#define ResolveScriptVariableOperandU8 target_0204c6d4
/* NAMES END */
#include "src/guided_codegen/usa/script_command.h"
extern "C" {
extern u8 gTouchInput[];
int GetInputStateByte810(u8 *), GetInputStateByte811(u8 *);
unsigned short *GetTouchPosition(u8 *);
}

extern "C" int BranchOnInputState(u8 *script) {
  u8 *command = (u8 *)&target_021cc998;
  u8 mode = 0;
  u8 expected = 0;
  u8 label = 0;
  ReadScriptBoolean(script, &mode, command + 4);
  ReadScriptBoolean(script, &expected, command + 12);
  ResolveScriptVariableOperandU8(script, &label, command + 20);
  if (label != 255) {
    if (mode) {
      if ((expected && GetInputStateByte810(gTouchInput)) ||
          (!expected && GetInputStateByte811(gTouchInput))) {
        JumpToScriptLabel(gTutorialScript, label, 0);
        return 0;
      }
    } else if (expected == (GetTouchPosition(gTouchInput)[2] != 0)) {
      JumpToScriptLabel(gTutorialScript, label, 0);
      return 0;
    }
  }
  return 1;
}
