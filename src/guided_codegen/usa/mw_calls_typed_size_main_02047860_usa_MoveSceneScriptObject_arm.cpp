/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdMoveBalloonPanel main_02047860_usa_MoveSceneScriptObject
#define ResolveScriptVariableOperandS16 target_0204c84c
#define ResolveScriptVariableOperandU16 target_0204c790
#define MoveBalloonPanel target_02044cf8
#define IsAnimationFinished target_02047940
#define ResolveScriptVariableOperandU8 target_0204c6d4
/* NAMES END */
#include "src/guided_codegen/usa/script_command.h"
#include "wwdiy/menu_ui.h"
extern "C" {
short ResolveScriptVariableOperandS16(u8 *, short *, const void *);
unsigned short ResolveScriptVariableOperandU16(u8 *, unsigned short *, const void *);
}
extern "C" {
int MoveBalloonPanel(TutorialBalloon *, int, int, int, int), IsAnimationFinished(u8 *motion);
}
/* Operand i of the current command (ScriptCommand.operands[i]), from the
 * command's address held in a register. */
#define OPERAND(command, i) ((command) + 4 + 8 * (i))

/* Script command 4: moves the tutorial balloon's panel to (x, y) over
 * `duration` frames with motion `mode` (operands 0-3), then waits until
 * its motion has finished. Returns 1 at once when there is no balloon or
 * the move was immediate, else 0. */
extern "C" int ScriptCmdMoveBalloonPanel(EventProc *proc) {
  if (!proc->balloon)
    return 1;
  if (!proc->waiting) {
    u8 *command = (u8 *)&target_021cc998;
    short x = 0, y = 0;
    unsigned short duration = 0;
    u8 mode = 0;
    ResolveScriptVariableOperandS16((u8 *)proc, &x, OPERAND(command, 0));
    ResolveScriptVariableOperandS16((u8 *)proc, &y, OPERAND(command, 1));
    ResolveScriptVariableOperandU16((u8 *)proc, &duration, OPERAND(command, 2));
    ResolveScriptVariableOperandU8((u8 *)proc, &mode, OPERAND(command, 3));
    if (MoveBalloonPanel(proc->balloon, x, y, duration, mode)) {
      proc->waiting = 1;
      return 0;
    }
    return 1;
  }
  /* The panel's motion: its time is its first word. */
  if (*(int *)proc->balloon->panel.motion > 0 &&
      !IsAnimationFinished(proc->balloon->panel.motion))
    return 0;
  proc->waiting = 0;
  return 0;
}
