#include "wwdiy/script_commands.h"

/* SCRIPT_OP_SLOT_POSITION: puts the screen position of a slot's control into two
 * script variables. Operands: slot, variable for x, variable for y. */
extern "C" int ScriptCmdSlotPosition(EventProc *proc) {
  u8 *command = (u8 *)&gScriptCommand;
  int slot = 0;
  u8 xVariable = 0;
  u8 yVariable = 0;
  ReadScriptS32(proc, &slot, SCRIPT_OPERAND(command, 0));
  ReadScriptU8(proc, &xVariable, SCRIPT_OPERAND(command, 1));
  ReadScriptU8(proc, &yVariable, SCRIPT_OPERAND(command, 2));
  if (slot < 0 || slot >= EVENT_PROC_SLOTS)
    return 1;
  if (EVENT_SLOT_CONTROL(proc, slot)) {
    if (xVariable < EVENT_SCRIPT_VARIABLES) {
      EventScriptOperand *variable = GetScriptVariableSlot(&gTutorialScript, xVariable);
      if (variable) {
        variable->kind = EVENT_OPERAND_SHORT;
        variable->data.half = EVENT_SLOT_CONTROL(proc, slot)->screenX;
      }
    }
    if (yVariable < EVENT_SCRIPT_VARIABLES) {
      EventScriptOperand *variable = GetScriptVariableSlot(&gTutorialScript, yVariable);
      if (variable) {
        variable->kind = EVENT_OPERAND_SHORT;
        variable->data.half = EVENT_SLOT_CONTROL(proc, slot)->screenY;
      }
    }
  }
  return 1;
}
