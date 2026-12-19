/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdIfSlot main_02049f64_usa_BranchOnSlotState
#define gScriptCommand target_021cc998
#define ReadScriptS32 target_0204ce94
#define ReadScriptBoolean target_0204c52c
#define ReadScriptU8 target_0204c6d4
#define JumpToScriptLabel target_02034f04
#define gTutorialScript target_021cc990
/* NAMES END */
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
