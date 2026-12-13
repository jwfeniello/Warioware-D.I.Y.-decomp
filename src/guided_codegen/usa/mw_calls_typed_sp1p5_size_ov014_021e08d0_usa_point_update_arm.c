/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestartControlAnimation target_0200f274
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "wwdiy/comic_home.h"
typedef int s32;
typedef unsigned char u8;

/* A callback as two words: the function and the adjustment. */
typedef struct Callback { s32 function, adjust; } Callback;
extern Callback gComicHomeCallbacks[COMIC_HOME_CALLBACKS];
extern s32 RestartControlAnimation();
extern s32 ActivateButtonAndPlaySound();

/* The copy buttons' Cancel (COMIC_CB_PRESS_CANCEL_COPY, proposed
 * PressCancelCopy): locks the scene's control and ends copying when its
 * animation ends (COMIC_CB_END_COPY); the prompt background's widget is
 * switched off. */
void ov014_021e08d0_usa_point_update(ComicHome *home, MenuSprite *button) {
    ActivateButtonAndPlaySound(home, button, 0, 1, 0);
    RestartControlAnimation(&home->base.control, COMIC_CONTROL_FRAMES);
    {
        Callback onDone;
        onDone.function = gComicHomeCallbacks[COMIC_CB_END_COPY].function;
        onDone.adjust = gComicHomeCallbacks[COMIC_CB_END_COPY].adjust - SCENE_CALLBACK_ADJUST;
        *(Callback *)&home->base.control.done = onDone;
    }
    home->base.control.flags |= SCENE_CONTROL_LOCKED;
    *COMIC_WIDGET_ACTIVE_FLAGS(home) &= ~1;
}
