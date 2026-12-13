/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetAnimationActive target_0200ee2c
#define RestartControlAnimation target_0200f274
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/comic_home.h"
extern "C" {
extern MemberCallbackRecord gComicHomeCallbacks[COMIC_HOME_CALLBACKS];
void SetAnimationActive(MenuSprite *, int);
void RestartControlAnimation(Keyboard *, int);
}

/* The keyboard's cancel (COMIC_CB_CANCEL_TITLE, proposed CancelComicTitle):
 * closes the keyboard (its animation, then COMIC_CB_TITLE_CANCELLED shows
 * the screen's controls again), stops the OK and random buttons and
 * switches off the prompt background's widget. */
extern "C" void ov014_021e1274_usa_UpdateSceneControls(ComicHome *home) {
  RestartControlAnimation(&home->keyboard, COMIC_CONTROL_FRAMES);
  {
    MemberCallbackRecord callback = gComicHomeCallbacks[COMIC_CB_TITLE_CANCELLED];
    callback.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    *(MemberCallbackRecord *)&home->keyboard.list.done = callback;
  }
  SetAnimationActive(&home->keyboard.okButton, 0);
  SetAnimationActive(&home->keyboard.randomButton, 0);
  *COMIC_WIDGET_ACTIVE_FLAGS(home) = (*COMIC_WIDGET_ACTIVE_FLAGS(home) & ~1);
}
