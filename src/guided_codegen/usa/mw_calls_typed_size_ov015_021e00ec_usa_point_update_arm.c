/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressPaintButton ov015_021e00ec_usa_point_update
#define ActivateButtonAndPlaySound target_02037bd4_a5
#define ResetMenuSoundState target_02005f8c_a2
#define RestartControlAnimation target_0200f274_a2
#define ShowControlWithParams target_02012198_a5
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/job_editor.h"

typedef struct CallbackWords { s32 function, adjust; } CallbackWords;
extern s32 gJobSelectedPart;
extern u8 target_020ca010[];
extern s32 gJobEditorTab;
extern CallbackWords gJobEditorCallbacks[];
extern void ResetMenuSoundState(u8 *, s32);
extern void RestartControlAnimation(SceneList *, unsigned short);
extern void ShowControlWithParams(SceneFade *, s32, s32, s32, u8);
extern void ActivateButtonAndPlaySound(s32, void *, u8, s32, s32);

/* The paint button (JOB_BUTTON_PAINT). On the title tab it locks the
 * scene's control and opens the title editor once the control's animation
 * ends (JOB_CB_EDIT_TITLE); on the parts tab, when a part is chosen, it
 * fades the screen out and then opens the graphics editor on the part
 * (JOB_CB_PAINT_PART). */
void PressPaintButton(JobEditor *editor, void *button)
{
  if (gJobEditorTab == JOB_TAB_TITLE) {
    ActivateButtonAndPlaySound((int)editor, button, 0, 1, 0);
    RestartControlAnimation(&editor->base.control, 8);
    {
        CallbackWords done;
        done.function = gJobEditorCallbacks[JOB_CB_EDIT_TITLE].function;
        done.adjust = gJobEditorCallbacks[JOB_CB_EDIT_TITLE].adjust - SCENE_CALLBACK_ADJUST;
        *(CallbackWords *)&editor->base.control.done = done;
    }
    editor->base.control.flags = editor->base.control.flags | SCENE_CONTROL_LOCKED;
  }
  else {
    ActivateButtonAndPlaySound((int)editor, button, 0, 1, 0);
    if (gJobSelectedPart != JOB_NO_PART) {
      ResetMenuSoundState(target_020ca010, 0x10);
      ShowControlWithParams(&editor->fade, 2, 0x10, 8, 1);
      {
          CallbackWords done;
          done.function = gJobEditorCallbacks[JOB_CB_PAINT_PART].function;
          done.adjust = gJobEditorCallbacks[JOB_CB_PAINT_PART].adjust - SCENE_CALLBACK_ADJUST;
          *(CallbackWords *)&editor->fade.done = done;
      }
    }
  }
}
