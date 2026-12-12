/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionEditorControl ov019_021f03ec_usa_PositionEditorControl
#define ResetEditorStageControls target_022011e0
#define PlaySoundOnce target_02005bbc
/* NAMES END */
typedef unsigned char u8;
#include "src/guided_codegen/usa/member_callback.h"
#include "wwdiy/microgame_editor.h"
extern "C" {
extern MemberCallbackRecord target_0220b5e0[];  /* the editor's member callbacks */
void ResetEditorStageControls(MicrogameEditor *, int drawGraphic), PlaySoundOnce(void *, int);
}

/* Sets the control's callback74 to editor callback 79 (this adjustment
 * reduced by 112), runs ResetEditorStageControls with drawGraphic set while
 * referenceSprite is hidden, and starts sound 47 on sound29E0 unless one
 * is playing (PlaySoundOnce, really "play once"; graphics_editor.md). */
extern "C" void PositionEditorControl(MicrogameEditor *editor,
                                      EditorControl *control) {
  {
    MemberCallbackRecord p = {target_0220b5e0[79].functionAddress,
                              target_0220b5e0[79].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&control->callback74 = p;
  }
  /* Bit 3 is CONTROL_VISIBLE, read with shifts (a bit-field read). */
  ResetEditorStageControls(editor, !(((unsigned)editor->referenceSprite.flags << 28) >> 31));
  PlaySoundOnce(editor->sound29E0, 47);
}
