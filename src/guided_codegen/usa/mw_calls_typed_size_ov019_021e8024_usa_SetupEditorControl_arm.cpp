/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupEditorControl_021e8024 ov019_021e8024_usa_SetupEditorControl
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
#define PlaySoundEffectAlt target_02005bb0
/* NAMES END */
#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
void ActivateButtonAndPlaySound(u8 *, int, int, int, int),
    ShowControlWithParams(u8 *, int, int, int, int), PlaySoundEffectAlt(u8 *, int);
}
/* This file uses ov019_editor_panel.h, whose EditorControl class clashes
 * with wwdiy/microgame_editor.h, so the scene is a byte pointer here.
 * Members of MicrogameEditor used below: */
#define EDITOR_LIST_CONTROL 0x2b1d8  /* listControl */
#define LIST_CONTROL_ON_FINISH 0xb4  /* its callback slot, as onFinish of a control */
#define EDITOR_SOUND_29E8 0x29e8     /* sound29E8 */

/* Button handler: animates the button, shows listControl
 * (ShowControlWithParams(.., 2, 16, 1, 1)) with callback 106 (this
 * adjustment reduced by 112 = 2 x 0x38, for the scene control) to run when
 * it finishes, and plays sound 16 on sound29E8. */
extern "C" void SetupEditorControl_021e8024(u8 *editor, int button) {
  ActivateButtonAndPlaySound(editor, button, 0, 1, 0);
  ShowControlWithParams(editor + EDITOR_LIST_CONTROL, 2, 16, 1, 1);
  MemberCallbackRecord p = {target_0220b5e0[106].functionAddress,
                            target_0220b5e0[106].encodedThisAdjustment - 112};
  *(MemberCallbackRecord *)(editor + EDITOR_LIST_CONTROL + LIST_CONTROL_ON_FINISH) = p;
  PlaySoundEffectAlt(editor + EDITOR_SOUND_29E8, 16);
}
