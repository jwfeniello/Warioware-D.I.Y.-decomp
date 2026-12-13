/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CancelJobTitle ov015_021e064c_usa_UpdateSceneControls
#define SetAnimationActive target_0200ee2c
#define RestartControlAnimation target_0200f274
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
#include "wwdiy/job_editor.h"
typedef unsigned char u8;
extern "C" {
extern u8 gJobEditorCallbacks[];
void SetAnimationActive(SceneSprite *, int);
void RestartControlAnimation(JobTitleEditor *, int);
}

/* JOB_CB_CANCEL_TITLE, the title editor's cancel: closes the editor
 * (JOB_CB_TITLE_CANCELLED runs once it is closed) and stops two of its
 * buttons. */
extern "C" void CancelJobTitle(JobEditor *editor) {
  RestartControlAnimation(&editor->titleEditor, 8);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(gJobEditorCallbacks + JOB_CB_TITLE_CANCELLED * 8);
    callback.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    *(MemberCallbackRecord *)&editor->titleEditor.done = callback;
  }
  SetAnimationActive(&editor->titleEditor.buttons[0], 0);
  SetAnimationActive(&editor->titleEditor.buttons[2], 0);
  /* Bit 0 of byte 0x2C of the scene base's first widget (0xCB0, unnamed in
   * scene.h); addressed from the scene, as widgets[0] compiles to other
   * address arithmetic. */
  ((u8 *)editor)[0xcb0] &= ~1;
}
