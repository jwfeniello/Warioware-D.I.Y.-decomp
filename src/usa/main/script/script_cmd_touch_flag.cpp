#include "wwdiy/script_commands.h"

/* SCRIPT_OP_TOUCH_FLAG: [on] stops the touch screen: the touch state is not
 * updated any more (TouchState.paused). No script in the game uses it. */
extern "C" int ScriptCmdTouchFlag(EventProc *proc) {
  u8 stop = 0;
  ReadScriptBoolean(proc, &stop, gScriptOperands);
  if (stop)
    TOUCH_STATE(&gTouchInput)->paused = 1;
  else
    TOUCH_STATE(&gTouchInput)->paused = 0;
  return 1;
}
