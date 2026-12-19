/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseScriptSlot main_0204ca2c_usa_ClearScriptObjectSlot
/* NAMES END */
#include "wwdiy/script_commands.h"

/* Lets go of the control in a slot of the script (EventProc.slots): unlocks it,
 * and its parent if that was locked with it, and empties the slot. Does nothing
 * for a slot marked to be kept (EventSlotBits.keep). */
extern "C" void ReleaseScriptSlot(EventProc *proc, int slot) {
  if (slot < 0 || slot >= EVENT_PROC_SLOTS)
    return;
  if (!EVENT_SLOT_CONTROL(proc, slot) || EVENT_SLOT_BITS(proc, slot).keep)
    return;
  if (EVENT_SLOT_BITS(proc, slot).withParent) {
    MenuList *parent = (MenuList *)EVENT_SLOT_CONTROL(proc, slot)->parent;
    if (parent) {
      parent->flags &= ~SCENE_CONTROL_LOCKED;
      parent->flags21 &= ~CONTROL_ALLOWED;
    }
  }
  EVENT_SLOT_CONTROL(proc, slot)->flags &= ~SCENE_CONTROL_LOCKED;
  EVENT_SLOT_CONTROL(proc, slot)->flags21 &= ~CONTROL_ALLOWED;
  EVENT_SLOT_CONTROL(proc, slot) = 0;
}
