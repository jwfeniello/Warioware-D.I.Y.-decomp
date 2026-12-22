#include "wwdiy/script_commands.h"
#include "wwdiy/decls/main_menu_ui.h"

extern "C" {
int ScriptMoveControl(EventProc *proc, void *control); /* 1 when it has to be waited for */
}

/* SCRIPT_OP_MOVE_MASK: moves the spotlight to (x, y) in some frames and waits
 * until it is there. */
extern "C" int ScriptCmdMoveMask(EventProc *proc) {
  if (!proc->mask)
    return 1;
  if (!proc->waiting) {
    if (ScriptMoveControl(proc, proc->mask)) {
      proc->waiting = 1;
    } else
      return 1;
  }
  if (!IsAnimationFinished(proc->mask->motion))
    return 0;
  proc->waiting = 0;
  return 0;
}
