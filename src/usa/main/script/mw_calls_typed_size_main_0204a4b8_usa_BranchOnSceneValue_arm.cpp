/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdIfMotionPreview main_0204a4b8_usa_BranchOnSceneValue
#define gScriptCommand target_021cc998
#define ReadScriptBoolean target_0204c52c
#define ReadScriptU8 target_0204c6d4
#define gTypeInfoCGTCEditor target_020c27b0
#define JumpToScriptLabel target_02034f04
#define gTutorialScript target_021cc990
/* NAMES END */
#include "wwdiy/microgame_editor.h"
#include "wwdiy/script_commands.h"

/* SCRIPT_OP_IF_MOTION_PREVIEW: in the microgame editor, jumps to a label while a
 * movement is being shown (MicrogameEditor.motionPreview), or while none is.
 * Operands: [expected], label. */
extern "C" int ScriptCmdIfMotionPreview(EventProc *proc) {
  u8 *command = (u8 *)&gScriptCommand;
  u8 expected = 0, label = 0;
  ReadScriptBoolean(proc, &expected, SCRIPT_OPERAND(command, 0));
  ReadScriptU8(proc, &label, SCRIPT_OPERAND(command, 1));
  if (label != EVENT_SCRIPT_NO_LABEL) {
    SCENE_AS(MicrogameEditor, editor, proc, gTypeInfoCGTCEditor);
    if (editor && expected == editor->motionPreview) {
      JumpToScriptLabel(&gTutorialScript, label, 0);
      return 0;
    }
  }
  return 1;
}
