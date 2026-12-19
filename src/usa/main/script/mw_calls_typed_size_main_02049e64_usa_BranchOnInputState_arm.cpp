/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdIfTouch main_02049e64_usa_BranchOnInputState
#define gTouchInput target_020c97d8
#define IsTouchDown target_020059d8
#define GetInputStateByte811 target_020059e0
#define GetTouchPosition target_020059b4
#define ReadScriptBoolean target_0204c52c
#define JumpToScriptLabel target_02034f04
#define gTutorialScript target_021cc990
#define gScriptCommand target_021cc998
#define ReadScriptU8 target_0204c6d4
/* NAMES END */
#include "generated/script_command.h"
extern "C" {
extern u8 gTouchInput[];
int IsTouchDown(u8 *), GetInputStateByte811(u8 *);
unsigned short *GetTouchPosition(u8 *);
}

extern "C" int ScriptCmdIfTouch(u8 *script) {
  u8 *command = (u8 *)&gScriptCommand;
  u8 mode = 0;
  u8 expected = 0;
  u8 label = 0;
  ReadScriptBoolean(script, &mode, command + 4);
  ReadScriptBoolean(script, &expected, command + 12);
  ReadScriptU8(script, &label, command + 20);
  if (label != 255) {
    if (mode) {
      if ((expected && IsTouchDown(gTouchInput)) ||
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
