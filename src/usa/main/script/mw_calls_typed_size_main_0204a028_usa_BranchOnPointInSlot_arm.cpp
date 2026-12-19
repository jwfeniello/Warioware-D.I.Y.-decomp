/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdIfInSlot main_0204a028_usa_BranchOnPointInSlot
#define ReadScriptS32 target_0204ce94
#define gScriptCommand target_021cc998
#define ReadScriptBoolean target_0204c52c
#define ReadScriptU8 target_0204c6d4
#define JumpToScriptLabel target_02034f04
#define gTutorialScript target_021cc990
/* NAMES END */
#include "wwdiy/script_commands.h"

/* A control with its virtual slot 10: whether a point, from its position, is in
 * its touch area. */
class TouchControl {
public:
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual void slot6();
  virtual void slot7();
  virtual void slot8();
  virtual void slot9();
  virtual int contains(short x, short y);
  u8 pad4[0x10 - 0x4];
  short screenX, screenY;          /* 0x10 as MenuSprite */
};

/* SCRIPT_OP_IF_IN_SLOT: jumps to a label when the point (x, y) is on the control in
 * a slot, or when it is not. Operands: slot, x, y, [inside], label. */
extern "C" int ScriptCmdIfInSlot(EventProc *proc) {
  u8 *command = (u8 *)&gScriptCommand;
  int slot = 0;
  int x = 0;
  int y = 0;
  u8 inside = 0;
  u8 label = 0;
  ReadScriptS32(proc, &slot, SCRIPT_OPERAND(command, 0));
  ReadScriptS32(proc, &x, SCRIPT_OPERAND(command, 1));
  ReadScriptS32(proc, &y, SCRIPT_OPERAND(command, 2));
  ReadScriptBoolean(proc, &inside, SCRIPT_OPERAND(command, 3));
  ReadScriptU8(proc, &label, SCRIPT_OPERAND(command, 4));
  // Never true: the retail code joins the two bounds with "and".
  if (slot < 0 && slot >= EVENT_PROC_SLOTS)
    return 0;
  if (label != EVENT_SCRIPT_NO_LABEL) {
    MenuSprite *control = EVENT_SLOT_CONTROL(proc, slot);
    bool hit = false;
    if (control) {
      TouchControl *region = (TouchControl *)control;
      if (region->contains((short)(x - region->screenX), (short)(y - region->screenY)))
        hit = true;
    }
    if (inside == hit) {
      JumpToScriptLabel(&gTutorialScript, label, 0);
      return 0;
    }
  }
  return 1;
}
