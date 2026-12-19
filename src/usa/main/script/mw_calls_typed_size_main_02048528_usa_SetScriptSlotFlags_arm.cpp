/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdSlotFlags main_02048528_usa_SetScriptSlotFlags
#define ReadScriptBoolean target_0204c52c
#define gScriptCommand target_021cc998
#define ReadScriptS32 target_0204ce94
/* NAMES END */
#include "wwdiy/script_commands.h"

/* SCRIPT_OP_SLOT_FLAGS: changes how the control in a slot is treated. Operands:
 * slot, then the bits of EventSlotBits: keep, stopPulse, withParent, slideOnto,
 * onRelease. */
extern "C" int ScriptCmdSlotFlags(EventProc *proc) {
  u8 *command = (u8 *)&gScriptCommand;
  int slot = 0;
  u8 keep = 0, stopPulse = 0, withParent = 0, slideOnto = 0, onRelease = 0;
  ReadScriptS32(proc, &slot, SCRIPT_OPERAND(command, 0));
  ReadScriptBoolean(proc, &keep, SCRIPT_OPERAND(command, 1));
  ReadScriptBoolean(proc, &stopPulse, SCRIPT_OPERAND(command, 2));
  ReadScriptBoolean(proc, &withParent, SCRIPT_OPERAND(command, 3));
  ReadScriptBoolean(proc, &slideOnto, SCRIPT_OPERAND(command, 4));
  ReadScriptBoolean(proc, &onRelease, SCRIPT_OPERAND(command, 5));
  if (slot < 0 || slot >= EVENT_HOLD_SLOTS)
    return 1;
  if (EVENT_SLOT_CONTROL(proc, slot)) {
    EVENT_SLOT_BITS(proc, slot).keep = keep;
    EVENT_SLOT_BITS(proc, slot).stopPulse = stopPulse;
    EVENT_SLOT_BITS(proc, slot).withParent = withParent;
    EVENT_SLOT_BITS(proc, slot).slideOnto = slideOnto;
    EVENT_SLOT_BITS(proc, slot).onRelease = onRelease;
  }
  return 1;
}
