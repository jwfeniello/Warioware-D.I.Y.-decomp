#include "generated/script_command.h"
#include "wwdiy/menu_ui.h"
extern "C" {
void StartDisplayFade(MenuSprite *, int, int, int, int);
}
/* Word 0xCC of a sprite (its image + 4): nonzero while its animation
 * plays. */
#define SPRITE_PLAYING(sprite) (*(int *)((u8 *)(sprite) + 0xcc))
/* Operand i of the current command (ScriptCommand.operands[i]) from the
 * command's address held in a register; &command->operands[i] compiles
 * differently. */
#define OPERAND(command, i) ((command) + 4 + 8 * (i))

/* Script command 1: plays the processor's animated sprite from frame
 * `first` to `last`, forwards or backwards, repeating or not (operands
 * 0-3; defaults forwards, 0 to 1, repeating). Returns 0 without doing
 * anything while the sprite still plays. */
extern "C" int ScriptCmdFade(EventProc *proc) {
  proc->waiting = 1;
  MenuSprite *sprite = proc->animation;
  if (sprite && SPRITE_PLAYING(sprite))
    return 0;
  if (sprite) {
    u8 *command = (u8 *)&gScriptCommand;
    u8 forward = 1;
    u8 repeat = 1;
    int first = 0;
    int last = 1;
    ReadScriptBoolean((u8 *)proc, &forward, OPERAND(command, 0));
    ReadScriptS32((u8 *)proc, &first, OPERAND(command, 1));
    ReadScriptS32((u8 *)proc, &last, OPERAND(command, 2));
    ReadScriptBoolean((u8 *)proc, &repeat, OPERAND(command, 3));
    StartDisplayFade(proc->animation, forward ? 1 : 2, first, last,
                    repeat);
  }
  proc->waiting = 0;
  return 0;
}
