#include "wwdiy/graphics_editor.h"
#include "wwdiy/script_commands.h"

/* SCRIPT_OP_IF_EFFECT_RUNNING: in the graphics editor, jumps to a label while a
 * fill is still spreading (GraphicsEditor.effectRunning), or when none is.
 * Operands: [expected], label. */
extern "C" int ScriptCmdIfEffectRunning(EventProc *proc) {
  u8 *command = (u8 *)&gScriptCommand;
  u8 expected = 0, label = 0;
  ReadScriptBoolean(proc, &expected, SCRIPT_OPERAND(command, 0));
  ReadScriptU8(proc, &label, SCRIPT_OPERAND(command, 1));
  if (label != EVENT_SCRIPT_NO_LABEL) {
    SCENE_AS(GraphicsEditor, editor, proc, gTypeInfoCGTGEditor);
    if (editor && expected == editor->effectRunning) {
      JumpToScriptLabel(&gTutorialScript, label, 0);
      return 0;
    }
  }
  return 1;
}
