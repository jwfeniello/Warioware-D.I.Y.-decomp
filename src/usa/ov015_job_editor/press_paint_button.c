typedef int s32;
typedef unsigned char u8;
#include "wwdiy/job_editor.h"

typedef struct CallbackWords { s32 function, adjust; } CallbackWords;
extern s32 gJobSelectedPart;
extern u8 gSound[];
extern s32 gJobEditorTab;
extern CallbackWords gJobEditorCallbacks[];
extern void StopMusic(u8 *, s32);
extern void StartMotionDelay(SceneList *, unsigned short);
extern void StartDisplayFade(SceneFade *, s32, s32, s32, u8);
extern void ShowButtonStateAndPlaySound(s32, void *, u8, s32, s32);

/* The paint button (JOB_BUTTON_PAINT). On the title tab it locks the
 * scene's control and opens the title editor once the control's animation
 * ends (JOB_CB_EDIT_TITLE); on the parts tab, when a part is chosen, it
 * fades the screen out and then opens the graphics editor on the part
 * (JOB_CB_PAINT_PART). */
void PressPaintButton(JobEditor *editor, void *button)
{
  if (gJobEditorTab == JOB_TAB_TITLE) {
    ShowButtonStateAndPlaySound((int)editor, button, 0, 1, 0);
    StartMotionDelay(&editor->base.control, 8);
    {
        CallbackWords done;
        done.function = gJobEditorCallbacks[JOB_CB_EDIT_TITLE].function;
        done.adjust = gJobEditorCallbacks[JOB_CB_EDIT_TITLE].adjust - SCENE_CALLBACK_ADJUST;
        *(CallbackWords *)&editor->base.control.done = done;
    }
    editor->base.control.flags = editor->base.control.flags | SCENE_CONTROL_LOCKED;
  }
  else {
    ShowButtonStateAndPlaySound((int)editor, button, 0, 1, 0);
    if (gJobSelectedPart != JOB_NO_PART) {
      StopMusic(gSound, 0x10);
      StartDisplayFade(&editor->fade, 2, 0x10, 8, 1);
      {
          CallbackWords done;
          done.function = gJobEditorCallbacks[JOB_CB_PAINT_PART].function;
          done.adjust = gJobEditorCallbacks[JOB_CB_PAINT_PART].adjust - SCENE_CALLBACK_ADJUST;
          *(CallbackWords *)&editor->fade.done = done;
      }
    }
  }
}
