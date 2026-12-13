/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateScriptInterpreter main_02046f10_usa_UpdateScriptInterpreter
#define IsTutorialScriptDone target_02034e88
#define gTutorialScript target_021cc990
#define UpdateChildWidgetsWithTime target_0200fef8
#define AdvanceScriptCommand target_02034ec0
#define UpdateScriptTouchInputAnimation target_0204cfe0
#define ExecuteScriptCommand target_0204700c
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
/* The tutorial script interpreter's state (data_021cc990): the current
 * command's operation at + 8. */
struct ScriptState {
  u8 pad[8];
  int operation;
};
extern "C" {
extern ScriptState gTutorialScript;
void UpdateChildWidgetsWithTime(EventProc *), AdvanceScriptCommand(ScriptState *),
    UpdateScriptTouchInputAnimation(EventProc *);
int IsTutorialScriptDone(ScriptState *), ExecuteScriptCommand(EventProc *, int);
}

/* The event processor's update (CEventProc). While a script runs and no
 * delay is pending (delayFrames, counted on list.timer), it copies its
 * visible bit to the list, then runs commands until one waits: after a
 * command it advances to the next one unless the command waits or asked
 * to run again (holdCommand); a command returning 0 also stops the frame
 * unless it is SCRIPT_COMMAND_WAIT or the script ended. Then the touch
 * input animation, when on. */
extern "C" void UpdateScriptInterpreter(EventProc *proc) {
  UpdateChildWidgetsWithTime(proc);
  ScriptState *state = &gTutorialScript;
  if (IsTutorialScriptDone(state))
    return;
  unsigned short delayFrames = proc->delayFrames;
  if (delayFrames) {
    if (proc->list.timer < (delayFrames << 12))
      return;
    proc->delayFrames = 0;
  }
  EventProcBits *flags = EVENT_PROC_BITS(proc);
  ((EventProcBits *)&proc->list.flags21)->visible = flags->visible;
  int result;
  int *operation;
  do {
    operation = &state->operation;
    if (!operation)
      break;
    result = ExecuteScriptCommand(proc, *operation);
    if (flags->holdCommand) {
      /* Cleared as a byte operation. */
      u8 bits = proc->flags;
      bits &= ~(1u << 4);
      proc->flags = bits;
    } else {
      if (!proc->waiting)
        AdvanceScriptCommand(state);
      if (!result && *operation != SCRIPT_COMMAND_WAIT && !IsTutorialScriptDone(state))
        break;
    }
  } while (!proc->waiting);
  if (flags->touchInput)
    UpdateScriptTouchInputAnimation(proc);
}
