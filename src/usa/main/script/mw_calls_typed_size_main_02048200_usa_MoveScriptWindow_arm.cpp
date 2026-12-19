/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdMoveMask main_02048200_usa_MoveScriptWindow
#define ScriptMoveControl target_0204c618
#define IsAnimationFinished target_02047940
/* NAMES END */
#include "wwdiy/script_commands.h"

extern "C" {
int ScriptMoveControl(EventProc *proc, void *control); /* 1 when it has to be waited for */
int IsAnimationFinished(u8 *motion);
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
