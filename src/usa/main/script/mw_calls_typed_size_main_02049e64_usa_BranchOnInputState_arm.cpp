/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdIfTouch main_02049e64_usa_BranchOnInputState
#define gTouchInput target_020c97d8
#define WasTouchPressed target_020059d8
#define WasTouchReleased target_020059e0
#define GetTouchPosition target_020059b4
#define ReadScriptBoolean target_0204c52c
#define JumpToScriptLabel target_02034f04
#define gTutorialScript target_021cc990
#define gScriptCommand target_021cc998
#define ReadScriptU8 target_0204c6d4
/* NAMES END */
#include "wwdiy/script_commands.h"
extern "C" {
int WasTouchPressed(TouchInput *);          /* it went down this frame */
int WasTouchReleased(TouchInput *); /* it was lifted this frame */
TouchPoint *GetTouchPosition(TouchInput *);
}

/* SCRIPT_OP_IF_TOUCH: jumps to a label when the pen is down, or up, as asked.
 * Operands: [this frame only]: it has just gone down (up), [down], label. */
extern "C" int ScriptCmdIfTouch(EventProc *proc) {
  u8 *command = (u8 *)&gScriptCommand;
  u8 thisFrame = 0;
  u8 down = 0;
  u8 label = 0;
  ReadScriptBoolean(proc, &thisFrame, SCRIPT_OPERAND(command, 0));
  ReadScriptBoolean(proc, &down, SCRIPT_OPERAND(command, 1));
  ReadScriptU8(proc, &label, SCRIPT_OPERAND(command, 2));
  if (label != EVENT_SCRIPT_NO_LABEL) {
    if (thisFrame) {
      if ((down && WasTouchPressed(&gTouchInput)) ||
          (!down && WasTouchReleased(&gTouchInput))) {
        JumpToScriptLabel(&gTutorialScript, label, 0);
        return 0;
      }
    } else if (down == (GetTouchPosition(&gTouchInput)->down != 0)) {
      JumpToScriptLabel(&gTutorialScript, label, 0);
      return 0;
    }
  }
  return 1;
}
