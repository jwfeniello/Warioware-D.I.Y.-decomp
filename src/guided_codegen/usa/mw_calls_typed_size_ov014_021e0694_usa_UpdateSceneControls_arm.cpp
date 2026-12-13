/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetControlVisibility target_0200ea20
#define RestartControlAnimation target_0200f274
#define DrawEditorPromptBackground target_02038ca0
#define ActivateButtonAndPlaySound target_02037bd4
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/comic_home.h"
extern "C" {
extern MemberCallbackRecord gComicHomeCallbacks[COMIC_HOME_CALLBACKS];
}
/* prompt_positions.h declares the scene and controls of these calls as
 * u8 pointers. */
#define SCENE(home) ((u8 *)(home))
extern "C" {
extern int gComicSelectedPanel;
void SetControlVisibility(SceneWidget *, int);
void RestartControlAnimation(SceneList *, int);
void DrawEditorPromptBackground(u8 *, CanvasSurface *, int);
}

/* The Copy button (COMIC_CB_PRESS_COPY, proposed PressCopyPanel): the
 * chosen panel becomes the one copied (copySource); locks the scene's
 * control, shows "Copy to where?" on the prompt background and starts
 * copying when the control's animation ends (COMIC_CB_START_COPY). */
extern "C" void ov014_021e0694_usa_UpdateSceneControls(ComicHome *home,
                                                       MenuSprite *button) {
  ActivateButtonAndPlaySound(SCENE(home), SCENE(button), 0, 1, 0);
  home->copySource = gComicSelectedPanel;
  RestartControlAnimation(&home->base.control, COMIC_CONTROL_FRAMES);
  {
    MemberCallbackRecord callback = gComicHomeCallbacks[COMIC_CB_START_COPY];
    callback.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    *(MemberCallbackRecord *)&home->base.control.done = callback;
  }
  home->base.control.flags = (home->base.control.flags | SCENE_CONTROL_LOCKED);
  SetControlVisibility(&home->base.widgets[0], 1);
  *COMIC_WIDGET_ACTIVE_FLAGS(home) = ((*COMIC_WIDGET_ACTIVE_FLAGS(home) & ~1) | 1);
  int message = GetMessageString(gMessageBank, COMIC_MSG_COPY_WHERE);
  DrawEditorPromptBackground(SCENE(home), &home->windowImage, message);
}
