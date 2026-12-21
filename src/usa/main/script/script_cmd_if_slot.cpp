#include "wwdiy/script_commands.h"

/* SCRIPT_OP_IF_SLOT: jumps to a label when a slot holds a control, or when it does
 * not. Operands: slot, [filled], label. */
extern "C" int ScriptCmdIfSlot(EventProc *proc) {
  u8 *command = (u8 *)&gScriptCommand;
  int slot = 0;
  u8 filled = 0;
  u8 label = 0;
  ReadScriptS32(proc, &slot, SCRIPT_OPERAND(command, 0));
  ReadScriptBoolean(proc, &filled, SCRIPT_OPERAND(command, 1));
  ReadScriptU8(proc, &label, SCRIPT_OPERAND(command, 2));
  // Never true: the retail code joins the two bounds with "and".
  if (slot < 0 && slot >= EVENT_PROC_SLOTS)
    return 0;
  if (label != EVENT_SCRIPT_NO_LABEL) {
    if ((filled && EVENT_SLOT_CONTROL(proc, slot)) ||
        (!filled && !EVENT_SLOT_CONTROL(proc, slot))) {
      JumpToScriptLabel(&gTutorialScript, label, 0);
      return 0;
    }
  }
  return 1;
}
