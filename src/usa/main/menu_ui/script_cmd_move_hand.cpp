#include "generated/script_command.h"
#include "wwdiy/menu_ui.h"
#include "wwdiy/decls/main_menu_ui.h"
extern "C" {
int ScriptMoveControl(EventProc *, MenuSprite *);
}
/* Word 0xF4 of the control (in MenuSprite.image): cleared while the script
 * moves it, set again after. */
#define CONTROL_WORD_F4(control) (*(int *)((u8 *)(control) + 0xf4))

/* Script command 8: moves control120 as the command says
 * (ScriptMoveControl) and waits until its motion has finished.
 * Returns 1 at once when there is no control or no move. */
extern "C" int ScriptCmdMoveHand(EventProc *proc) {
  if (!proc->control120)
    return 1;
  if (!proc->waiting) {
    if (ScriptMoveControl(proc, proc->control120)) {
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
