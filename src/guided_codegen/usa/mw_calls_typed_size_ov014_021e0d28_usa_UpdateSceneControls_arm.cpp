/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetAnimationActive target_0200ee2c
#define RestartControlAnimation target_0200f274
#define ActivateButtonAndPlaySound target_02037bd4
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
void SetAnimationActive(MenuSprite *, int);
void RestartControlAnimation(SceneList *, int);
}

/* The import picker's OK (COMIC_CB_PRESS_IMPORT_OK, proposed
 * PressImportPanelOk): switches off the prompt background's widget and
 * the other-comic button's animation, locks the scene's control and asks
 * "Import this panel?" when its animation ends (COMIC_CB_ASK_IMPORT). */
extern "C" void ov014_021e0d28_usa_UpdateSceneControls(ComicHome *home,
                                                       MenuSprite *button) {
  ActivateButtonAndPlaySound(SCENE(home), SCENE(button), 0, 1, 0);
  *COMIC_WIDGET_ACTIVE_FLAGS(home) = (*COMIC_WIDGET_ACTIVE_FLAGS(home) & ~1);
  RestartControlAnimation(&home->base.control, COMIC_CONTROL_FRAMES);
  {
    MemberCallbackRecord callback = gComicHomeCallbacks[COMIC_CB_ASK_IMPORT];
    callback.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    *(MemberCallbackRecord *)&home->base.control.done = callback;
  }
  SetAnimationActive(&home->importSprites[COMIC_IMPORT_OTHER], 0);
  home->base.control.flags = (home->base.control.flags | SCENE_CONTROL_LOCKED);
}
