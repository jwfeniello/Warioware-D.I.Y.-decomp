#include "wwdiy/graphics_editor.h"
#include "wwdiy/script_commands.h"

extern "C" int IsGraphicsLayerCovered(GraphicsEditor *);

/* SCRIPT_OP_IF_LAYER_COVERED: in the graphics editor, jumps to a label when the
 * drawing covers the guide (IsGraphicsLayerCovered), or when it does not yet: how
 * a lesson knows that the player has finished the picture. Operands: [expected],
 * label. */
extern "C" int ScriptCmdIfLayerCovered(EventProc *proc) {
  u8 *command = (u8 *)&gScriptCommand;
  u8 expected = 0, label = 0;
  ReadScriptBoolean(proc, &expected, SCRIPT_OPERAND(command, 0));
  ReadScriptU8(proc, &label, SCRIPT_OPERAND(command, 1));
  if (label != EVENT_SCRIPT_NO_LABEL) {
    SCENE_AS(GraphicsEditor, editor, proc, gTypeInfoCGTGEditor);
    if (editor && expected == IsGraphicsLayerCovered(editor)) {
      JumpToScriptLabel(&gTutorialScript, label, 0);
      return 0;
    }
  }
  return 1;
}
