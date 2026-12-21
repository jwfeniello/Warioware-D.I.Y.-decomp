#include "wwdiy/graphics_editor.h"
#include "wwdiy/microgame_editor.h"
#include "wwdiy/script_commands.h"

#define RECT_EDGES 4

/* SCRIPT_OP_READ_RECT: puts the four edges of what the player is marking into
 * script variables: the rectangle being drawn in the graphics editor (CGTGEditor),
 * or the area of a movement in the microgame editor (CGTCEditor). Operands: four
 * variables. */
extern "C" int ScriptCmdReadRect(EventProc *proc) {
  u8 *command = (u8 *)&gScriptCommand;
  {
    SCENE_AS(GraphicsEditor, editor, proc, gTypeInfoCGTGEditor);
    if (editor) {
      for (int i = 0; i < RECT_EDGES; i++) {
        u8 index = 0;
        ReadScriptU8(proc, &index, SCRIPT_OPERAND(command, i));
        if (index < EVENT_SCRIPT_VARIABLES) {
          EventScriptOperand *variable = GetScriptVariableSlot(&gTutorialScript, index);
          if (variable) {
            variable->kind = EVENT_OPERAND_INT;
            switch (i) {
            case 0:
              variable->data.word = editor->rectX0;
              break;
            case 1:
              variable->data.word = editor->rectY0;
              break;
            case 2:
              variable->data.word = editor->rectX1;
              break;
            case 3:
              variable->data.word = editor->rectY1;
              break;
            }
          }
        }
      }
    }
  }
  {
    SCENE_AS(MicrogameEditor, editor, proc, gTypeInfoCGTCEditor);
    if (editor) {
      for (int i = 0; i < RECT_EDGES; i++) {
        u8 index = 0;
        ReadScriptU8(proc, &index, SCRIPT_OPERAND(command, i));
        if (index < EVENT_SCRIPT_VARIABLES) {
          EventScriptOperand *variable = GetScriptVariableSlot(&gTutorialScript, index);
          if (variable) {
            variable->kind = EVENT_OPERAND_INT;
            switch (i) {
            case 0:
              variable->data.word = editor->areaLeft;
              break;
            case 1:
              variable->data.word = editor->areaTop;
              break;
            case 2:
              variable->data.word = editor->areaRight;
              break;
            case 3:
              variable->data.word = editor->areaBottom;
              break;
            }
          }
        }
      }
    }
  }
  return 1;
}
