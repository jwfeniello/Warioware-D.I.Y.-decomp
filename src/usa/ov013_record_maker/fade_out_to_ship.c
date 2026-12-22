#include "wwdiy/record_home.h"
#include "wwdiy/decls/main_display.h"

typedef int s32;

extern int gSound;  /* probably the menu music player */
extern SceneCallback gRecordHomeHandlers[];
extern int StopMusic();

/* "Ship it?", yes (HOME_HANDLER_SHIP_CONFIRMED): fades the screen out,
 * then goes to the ship scene (HOME_HANDLER_GO_SHIP), and fades the menu
 * music out. The second argument is not used. */
void FadeOutToShip(RecordHome *home, void *unused) {
    struct Point { s32 x, y; } point;
    StartDisplayFade(&home->fade, RECORD_HOME_FADE_OUT, RECORD_HOME_FADE_FRAMES, 1, 1);
    point.x = gRecordHomeHandlers[HOME_HANDLER_GO_SHIP].function;
    point.y = gRecordHomeHandlers[HOME_HANDLER_GO_SHIP].adjust - SCENE_CALLBACK_ADJUST;
    *(struct Point *)&home->fade.done = point;
    StopMusic(&gSound, HOME_MUSIC_FADE_FRAMES);
}
