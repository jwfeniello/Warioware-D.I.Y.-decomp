/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdPulseControl main_0204b83c_usa_ApplyCommandAtPosition
#define SetSpritePulse target_0200fab4
#define ReadScriptS16 target_0204c84c
#define SetControlVisibility target_0200ea20
#define gScriptCommand target_021cc998
#define ReadScriptBoolean target_0204c52c
#define ReadScriptS8 target_0204d2f8
/* NAMES END */
#include "wwdiy/script_commands.h"

extern "C" void SetSpritePulse(MenuSprite *sprite, int on, int value);

/* SCRIPT_OP_PULSE_CONTROL: makes the control at (x, y) flash to draw the player's eye
 * to it, or ends that. Operands: x, y, [on], a value for SetSpritePulse. The
 * script's own widget hides itself while it looks. */
extern "C" int ScriptCmdPulseControl(EventProc *proc) {
  u8 *command = (u8 *)&gScriptCommand;
  u8 on = 0;
  short x = 0;
  short y = 0;
  signed char value = 0;
  ReadScriptS16(proc, &x, SCRIPT_OPERAND(command, 0));
  ReadScriptS16(proc, &y, SCRIPT_OPERAND(command, 1));
  ReadScriptBoolean(proc, &on, SCRIPT_OPERAND(command, 2));
  ReadScriptS8(proc, &value, SCRIPT_OPERAND(command, 3));
  SetControlVisibility(proc, 0);
  void *scene = proc->list.parent;
  MenuSprite *control = FIND_SCENE_CONTROL(scene, x, y);
  SetControlVisibility(proc, 1);
  if (control)
    SetSpritePulse(control, on, value);
  return 1;
}
