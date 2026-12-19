/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdHoldControl main_02048254_usa_SelectScriptObjectAtPoint
#define ReleaseScriptSlot target_0204ca2c
#define ReadScriptS16 target_0204c84c
#define ReadScriptBoolean target_0204c52c
#define SetControlVisibility target_0200ea20
#define gScriptCommand target_021cc998
#define ReadScriptS32 target_0204ce94
#define ReadScriptU8 target_0204c6d4
/* NAMES END */
#include "wwdiy/script_commands.h"

extern "C" void ReleaseScriptSlot(EventProc *proc, int slot);

/* SCRIPT_OP_HOLD_CONTROL: lets the player use the control at (x, y) and puts it
 * into a slot (0-3); its use makes the script jump to the label. Operands: slot,
 * x, y, label, [locked] (the control itself does not react), [wait until there
 * is a control]. (-1, -1) changes the label and lock of the control already in
 * the slot. The script's own widget hides itself while it looks. */
extern "C" int ScriptCmdHoldControl(EventProc *proc) {
  u8 *command = (u8 *)&gScriptCommand;
  int slot = 0;
  short x = 0, y = 0;
  u8 label = 0, locked = 0, wait = 0;
  ReadScriptS32(proc, &slot, SCRIPT_OPERAND(command, 0));
  ReadScriptS16(proc, &x, SCRIPT_OPERAND(command, 1));
  ReadScriptS16(proc, &y, SCRIPT_OPERAND(command, 2));
  ReadScriptU8(proc, &label, SCRIPT_OPERAND(command, 3));
  ReadScriptBoolean(proc, &locked, SCRIPT_OPERAND(command, 4));
  ReadScriptBoolean(proc, &wait, SCRIPT_OPERAND(command, 5));
  if (slot < 0 || slot >= EVENT_HOLD_SLOTS)
    return 1;
  if (label == EVENT_SCRIPT_NO_LABEL)
    return 1;
  if (x == -1 && y == -1) {
    if (!EVENT_SLOT_CONTROL(proc, slot))
      return 0;
    EVENT_SLOT_LABEL(proc, slot) = label;
    EVENT_SLOT_BITS(proc, slot).locked = locked;
    MENU_CONTROL_BITS(EVENT_SLOT_CONTROL(proc, slot))->locked = locked;
    HELD_CONTROL_BITS(EVENT_SLOT_CONTROL(proc, slot))->allowed = !locked;
    return 1;
  }
  SetControlVisibility(proc, 0);
  void *scene = proc->list.parent;
  MenuSprite *found = FIND_SCENE_CONTROL(scene, x, y);
  SetControlVisibility(proc, 1);
  if (found && !EVENT_SLOT_BITS(proc, slot).keep) {
    ReleaseScriptSlot(proc, slot);
    EVENT_SLOT_CONTROL(proc, slot) = found;
    EVENT_SLOT_LABEL(proc, slot) = label;
    EVENT_SLOT_BITS(proc, slot).locked = locked;
    EVENT_SLOT_BITS(proc, slot).stopPulse = 0;
    EVENT_SLOT_BITS(proc, slot).withParent = 0;
    EVENT_SLOT_BITS(proc, slot).keep = 0;
    EVENT_SLOT_BITS(proc, slot).slideOnto = 0;
    EVENT_SLOT_BITS(proc, slot).onRelease = 0;
    MENU_CONTROL_BITS(EVENT_SLOT_CONTROL(proc, slot))->locked = locked;
    HELD_CONTROL_BITS(EVENT_SLOT_CONTROL(proc, slot))->allowed = !locked;
    proc->waiting = 0;
    return 1;
  }
  if (wait)
    proc->waiting = 1;
  return 0;
}
