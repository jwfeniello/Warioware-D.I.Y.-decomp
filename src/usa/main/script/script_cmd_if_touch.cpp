#include "wwdiy/script_commands.h"
extern "C" {
int WasTouchPressed(TouchInput *);          /* it went down this frame */
int WasTouchReleased(TouchInput *); /* it was lifted this frame */
TouchSample *GetTouchPosition(TouchInput *);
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
