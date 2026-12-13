/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "wwdiy/comic_home.h"
typedef int s32;
typedef unsigned char u8;

/* A callback as two words: the function and the adjustment. */
typedef struct Callback { s32 function, adjust; } Callback;
extern int target_020ca010;
extern Callback gComicHomeCallbacks[COMIC_HOME_CALLBACKS];
extern int ResetMenuSoundState(), ShowControlWithParams(), ActivateButtonAndPlaySound();

/* The View button (COMIC_CB_PRESS_VIEW, proposed PressViewComic): fades out
 * with the menu music, then opens the comic player (COMIC_CB_VIEW). */
void ov014_021dfed0_usa_point_sound(ComicHome *home, MenuSprite *button) {
    Callback onFaded;
    ActivateButtonAndPlaySound(home, button, 0, 1, 0);
    ShowControlWithParams(&home->fade, COMIC_FADE_OUT, COMIC_FADE_FRAMES, 1, 1);
    onFaded.function = gComicHomeCallbacks[COMIC_CB_VIEW].function;
    onFaded.adjust = gComicHomeCallbacks[COMIC_CB_VIEW].adjust - SCENE_CALLBACK_ADJUST;
    *(Callback *)&home->fade.done = onFaded;
    ResetMenuSoundState(&target_020ca010, COMIC_MUSIC_FADE_FRAMES);
}
