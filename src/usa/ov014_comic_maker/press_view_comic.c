#include "wwdiy/comic_home.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_game_systems.h"
typedef int s32;
typedef unsigned char u8;

/* A callback as two words: the function and the adjustment. */
typedef struct Callback { s32 function, adjust; } Callback;
extern int gSound;
extern Callback gComicHomeCallbacks[COMIC_HOME_CALLBACKS];
extern int StopMusic();

/* The View button (COMIC_CB_PRESS_VIEW, proposed PressViewComic): fades out
 * with the menu music, then opens the comic player (COMIC_CB_VIEW). */
void ov014_021dfed0_usa_point_sound(ComicHome *home, MenuSprite *button) {
    Callback onFaded;
    ShowButtonStateAndPlaySound(home, button, 0, 1, 0);
    StartDisplayFade(&home->fade, COMIC_FADE_OUT, COMIC_FADE_FRAMES, 1, 1);
    onFaded.function = gComicHomeCallbacks[COMIC_CB_VIEW].function;
    onFaded.adjust = gComicHomeCallbacks[COMIC_CB_VIEW].adjust - SCENE_CALLBACK_ADJUST;
    *(Callback *)&home->fade.done = onFaded;
    StopMusic(&gSound, COMIC_MUSIC_FADE_FRAMES);
}
