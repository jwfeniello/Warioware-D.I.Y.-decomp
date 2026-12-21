#include "wwdiy/script_commands.h"

extern "C" void SelectMaskWindow(MenuMask *mask, int screen, int window);

/* SCRIPT_OP_MASK_WINDOW: says which hardware window the spotlight mask uses.
 * Operands: the screen (16 main, 32 sub) and the window. */
extern "C" int ScriptCmdMaskWindow(EventProc *proc) {
  if (proc->mask) {
    u8 *command = (u8 *)&gScriptCommand;
    int screen = 0, window = 0;
    ReadScriptS32(proc, &screen, SCRIPT_OPERAND(command, 0));
    ReadScriptS32(proc, &window, SCRIPT_OPERAND(command, 1));
    SelectMaskWindow(proc->mask, screen, window);
  }
  return 1;
}
