/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "wwdiy/comic_home.h"
typedef int s32;

/* A callback as two words: the function and the adjustment. */
typedef struct Callback { s32 function, adjust; } Callback;
extern Callback gComicHomeCallbacks[COMIC_HOME_CALLBACKS];
extern s32 ShowControlWithParams();
extern s32 ActivateButtonAndPlaySound();

/* The import picker's other-comic button (COMIC_CB_PRESS_OTHER_COMIC,
 * proposed PressOtherComic): fades out, then returns to the shop to choose
 * another comic (COMIC_CB_CHOOSE_OTHER_COMIC). */
void ov014_021e0cc0_usa_point_update(ComicHome *home, MenuSprite *button) {
    ActivateButtonAndPlaySound(home, button, 0, 1, 0);
    ShowControlWithParams(&home->fade, COMIC_FADE_OUT, COMIC_FADE_FRAMES, 1, 1);
    {
        Callback onFaded;
        onFaded.function = gComicHomeCallbacks[COMIC_CB_CHOOSE_OTHER_COMIC].function;
        onFaded.adjust = gComicHomeCallbacks[COMIC_CB_CHOOSE_OTHER_COMIC].adjust - SCENE_CALLBACK_ADJUST;
        *(Callback *)&home->fade.done = onFaded;
    }
}
