/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdWait main_020475ac_usa_WaitForScriptConditions
#define ReadScriptBoolean target_0204c52c
#define gTouchInput target_020c97d8
#define gKeyInput target_020c975c
#define GetInputStateByte810 target_020059d8
#define GetInputStateByte811 target_020059e0
#define ResolveScriptVariableOperandS32 target_0204ce94
/* NAMES END */
#include "src/guided_codegen/usa/script_command.h"
#include "wwdiy/menu_ui.h"
extern "C" {
extern u8 gTouchInput[];
extern int gKeyInput[];
int GetInputStateByte810(u8 *), GetInputStateByte811(u8 *);
}
/* Operand i of the current command (ScriptCommand.operands[i]), from the
 * command's address held in a register. */
#define OPERAND(command, i) ((command) + 4 + 8 * (i))
/* Word 0xCC of a sprite: nonzero while its animation plays. */
#define SPRITE_PLAYING(sprite) (*(int *)((u8 *)(sprite) + 0xcc))

/* Script command 2 (SCRIPT_COMMAND_WAIT): waits until all of its
 * conditions hold, then returns its result operand. Operands: the result,
 * wait for a touch or A, wait for a release, wait for the animated sprite
 * to stop, and a number of frames (counted on list.timer from the start
 * of the wait). Returns 0 while waiting. */
extern "C" int ScriptCmdWait(EventProc *proc) {
  u8 *command = (u8 *)&target_021cc998;
  if (!proc->waiting)
    proc->list.timer = 0;
  proc->waiting = 1;
  u8 result = 0, press = 0, release = 0, animation = 0;
  int frames = 0;
  ReadScriptBoolean((u8 *)proc, &result, OPERAND(command, 0));
  ReadScriptBoolean((u8 *)proc, &press, OPERAND(command, 1));
  ReadScriptBoolean((u8 *)proc, &release, OPERAND(command, 2));
  ReadScriptBoolean((u8 *)proc, &animation, OPERAND(command, 3));
  ResolveScriptVariableOperandS32((u8 *)proc, &frames, OPERAND(command, 4));
  if (press && !GetInputStateByte810(gTouchInput) && !(gKeyInput[1] & 1))
    return 0;
  if (release && !GetInputStateByte811(gTouchInput))
    return 0;
  if (animation && proc->animation &&
      SPRITE_PLAYING(proc->animation))
    return 0;
  if (proc->list.timer >= (frames << 12)) {
    proc->waiting = 0;
    return result;
  }
  return 0;
}
