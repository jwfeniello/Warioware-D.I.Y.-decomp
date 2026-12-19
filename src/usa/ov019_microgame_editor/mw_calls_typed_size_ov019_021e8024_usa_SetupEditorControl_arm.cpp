/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LeaveLessonEditor ov019_021e8024_usa_SetupEditorControl
#define StartDisplayFade target_02012198
#define ShowButtonStateAndPlaySound target_02037bd4
#define StopSoundEffect target_02005bb0
#define gMicrogameEditorCallbacks target_0220b5e0
/* NAMES END */
#include "generated/ov019_editor_panel.h"
extern "C" {
void ShowButtonStateAndPlaySound(u8 *, int, int, int, int),
    StartDisplayFade(u8 *, int, int, int, int), StopSoundEffect(u8 *, int);
}
/* This file uses ov019_editor_panel.h, whose EditorControl class clashes
 * with wwdiy/microgame_editor.h, so the scene is a byte pointer here.
 * Members of MicrogameEditor used below: */
#define EDITOR_LIST_CONTROL 0x2b1d8  /* listControl */
#define LIST_CONTROL_ON_FINISH 0xb4  /* its callback slot, as onFinish of a control */
#define EDITOR_SOUND_29E8 0x29e8     /* sound29E8 */

/* Button handler: animates the button, shows listControl
 * (StartDisplayFade(.., 2, 16, 1, 1)) with callback 106 (this
 * adjustment reduced by 112 = 2 x 0x38, for the scene control) to run when
 * it finishes, and plays sound 16 on sound29E8. */
extern "C" void LeaveLessonEditor(u8 *editor, int button) {
  ShowButtonStateAndPlaySound(editor, button, 0, 1, 0);
  StartDisplayFade(editor + EDITOR_LIST_CONTROL, 2, 16, 1, 1);
  MemberCallbackRecord p = {gMicrogameEditorCallbacks[106].functionAddress,
                            gMicrogameEditorCallbacks[106].encodedThisAdjustment - 112};
  *(MemberCallbackRecord *)(editor + EDITOR_LIST_CONTROL + LIST_CONTROL_ON_FINISH) = p;
  StopSoundEffect(editor + EDITOR_SOUND_29E8, 16);
}
