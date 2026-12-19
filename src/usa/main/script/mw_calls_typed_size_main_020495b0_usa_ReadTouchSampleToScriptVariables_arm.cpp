/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdReadTouch main_020495b0_usa_ReadTouchSampleToScriptVariables
#define GetTouchPosition target_020059b4
#define ReadScriptU8 target_0204c6d4
#define GetScriptVariableSlot target_02048db8
#define gTutorialScript target_021cc990
#define gTouchInput target_020c97d8
#define gScriptCommand target_021cc998
/* NAMES END */
#include "wwdiy/script_commands.h"
extern "C" {
TouchPoint *GetTouchPosition(TouchInput *);
}

/* SCRIPT_OP_READ_TOUCH: puts the touch position and whether the pen is down into
 * script variables. Operands: the variables for x, y and down. */
extern "C" int ScriptCmdReadTouch(EventProc *proc) {
  u8 *command = (u8 *)&gScriptCommand;
  u8 xVariable = 0, yVariable = 0, downVariable = 0;
  ReadScriptU8(proc, &xVariable, SCRIPT_OPERAND(command, 0));
  ReadScriptU8(proc, &yVariable, SCRIPT_OPERAND(command, 1));
  ReadScriptU8(proc, &downVariable, SCRIPT_OPERAND(command, 2));
  if (xVariable < EVENT_SCRIPT_VARIABLES) {
    EventScriptOperand *variable = GetScriptVariableSlot(&gTutorialScript, xVariable);
    if (variable) {
      variable->kind = EVENT_OPERAND_SHORT;
      variable->data.half = GetTouchPosition(&gTouchInput)->x;
    }
  }
  if (yVariable < EVENT_SCRIPT_VARIABLES) {
    EventScriptOperand *variable = GetScriptVariableSlot(&gTutorialScript, yVariable);
    if (variable) {
      variable->kind = EVENT_OPERAND_SHORT;
      variable->data.half = GetTouchPosition(&gTouchInput)->y;
    }
  }
  if (downVariable < EVENT_SCRIPT_VARIABLES) {
    EventScriptOperand *variable = GetScriptVariableSlot(&gTutorialScript, downVariable);
    if (variable) {
      variable->kind = EVENT_OPERAND_BYTE;
      variable->data.unsignedByte = GetTouchPosition(&gTouchInput)->down != 0;
    }
  }
  return 1;
}
