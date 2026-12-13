/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetMotionReverse target_0200ee2c
#define StartMotionDelay target_0200f274
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/comic_home.h"
extern "C" {
extern MemberCallbackRecord gComicHomeCallbacks[COMIC_HOME_CALLBACKS];
void SetMotionReverse(MenuSprite *, int);
void StartMotionDelay(Keyboard *, int);
}

/* The keyboard's cancel (COMIC_CB_CANCEL_TITLE, proposed CancelComicTitle):
 * closes the keyboard (its animation, then COMIC_CB_TITLE_CANCELLED shows
 * the screen's controls again), stops the OK and random buttons and
 * switches off the prompt background's widget. */
extern "C" void ov014_021e1274_usa_UpdateSceneControls(ComicHome *home) {
  StartMotionDelay(&home->keyboard, COMIC_CONTROL_FRAMES);
  {
    MemberCallbackRecord callback = gComicHomeCallbacks[COMIC_CB_TITLE_CANCELLED];
    callback.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    *(MemberCallbackRecord *)&home->keyboard.list.done = callback;
  }
  SetMotionReverse(&home->keyboard.okButton, 0);
  SetMotionReverse(&home->keyboard.randomButton, 0);
  *COMIC_WIDGET_ACTIVE_FLAGS(home) = (*COMIC_WIDGET_ACTIVE_FLAGS(home) & ~1);
}
