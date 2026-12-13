/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdMoveControl main_02047db4_usa_MoveScriptPanel
#define ApplyScriptObjectPosition target_0204c618
#define IsAnimationFinished target_02047940
/* NAMES END */
#include "src/guided_codegen/usa/script_command.h"
#include "wwdiy/menu_ui.h"
extern "C" {
int ApplyScriptObjectPosition(EventProc *, MenuSprite *), IsAnimationFinished(u8 *motion);
}
/* Word 0xF4 of the control (in MenuSprite.image): cleared while the script
 * moves it, set again after. */
#define CONTROL_WORD_F4(control) (*(int *)((u8 *)(control) + 0xf4))

/* Script command 8: moves control120 as the command says
 * (ApplyScriptObjectPosition) and waits until its motion has finished.
 * Returns 1 at once when there is no control or no move. */
extern "C" int ScriptCmdMoveControl(EventProc *proc) {
  if (!proc->control120)
    return 1;
  if (!proc->waiting) {
    if (ApplyScriptObjectPosition(proc, proc->control120)) {
      proc->waiting = 1;
      CONTROL_WORD_F4(proc->control120) = 0;
    } else
      return 1;
  }
  if (!IsAnimationFinished(proc->control120->motion))
    return 0;
  proc->waiting = 0;
  CONTROL_WORD_F4(proc->control120) = 1;
  return 0;
}
