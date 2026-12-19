/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdIfRecordDrag main_0204a560_usa_BranchOnSceneValue
#define gScriptCommand target_021cc998
#define ReadScriptBoolean target_0204c52c
#define ReadScriptU8 target_0204c6d4
#define gTypeInfoCRTEditor target_020c2840
#define JumpToScriptLabel target_02034f04
#define gTutorialScript target_021cc990
/* NAMES END */
#include "wwdiy/music_editor.h"
#include "wwdiy/script_commands.h"

/* SCRIPT_OP_IF_RECORD_DRAG: in the record editor (CRTEditor), jumps to a label
 * while the player drags a bar of music, or while not. Operands: [expected],
 * label. */
extern "C" int ScriptCmdIfRecordDrag(EventProc *proc) {
  u8 *command = (u8 *)&gScriptCommand;
  u8 expected = 0, label = 0;
  ReadScriptBoolean(proc, &expected, SCRIPT_OPERAND(command, 0));
  ReadScriptU8(proc, &label, SCRIPT_OPERAND(command, 1));
  if (label != EVENT_SCRIPT_NO_LABEL) {
    SCENE_AS(ArrangementScene, editor, proc, gTypeInfoCRTEditor);
    if (editor && expected == (editor->barDragActive || editor->endDragActive)) {
      JumpToScriptLabel(&gTutorialScript, label, 0);
      return 0;
    }
  }
  return 1;
}
