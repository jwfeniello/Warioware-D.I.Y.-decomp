#include "wwdiy/microgame_editor.h"
#include "wwdiy/script_commands.h"

/* SCRIPT_OP_IF_PREVIEW_WON: in the microgame editor, jumps to a label when the
 * player won the last preview, or when not. Operands: [expected], label. */
extern "C" int ScriptCmdIfPreviewWon(EventProc *proc) {
  u8 *command = (u8 *)&gScriptCommand;
  u8 expected = 0, label = 0;
  ReadScriptBoolean(proc, &expected, SCRIPT_OPERAND(command, 0));
  ReadScriptU8(proc, &label, SCRIPT_OPERAND(command, 1));
  if (label != EVENT_SCRIPT_NO_LABEL) {
    SCENE_AS(MicrogameEditor, editor, proc, gTypeInfoCGTCEditor);
    if (editor && expected == (u8)editor->pad2B764) {
      JumpToScriptLabel(&gTutorialScript, label, 0);
      return 0;
    }
  }
  return 1;
}
