/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FadeOutToShip ov013_021e161c_usa_point_sound
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
/* NAMES END */
#include "wwdiy/record_home.h"

typedef int s32;

extern int target_020ca010;  /* probably the menu music player */
extern SceneCallback gRecordHomeHandlers[];
extern int ResetMenuSoundState(), ShowControlWithParams();

/* "Ship it?", yes (HOME_HANDLER_SHIP_CONFIRMED): fades the screen out,
 * then goes to the ship scene (HOME_HANDLER_GO_SHIP), and fades the menu
 * music out. The second argument is not used. */
void FadeOutToShip(RecordHome *home, void *unused) {
    struct Point { s32 x, y; } point;
    ShowControlWithParams(&home->fade, RECORD_HOME_FADE_OUT, RECORD_HOME_FADE_FRAMES, 1, 1);
    point.x = gRecordHomeHandlers[HOME_HANDLER_GO_SHIP].function;
    point.y = gRecordHomeHandlers[HOME_HANDLER_GO_SHIP].adjust - SCENE_CALLBACK_ADJUST;
    *(struct Point *)&home->fade.done = point;
    ResetMenuSoundState(&target_020ca010, HOME_MUSIC_FADE_FRAMES);
}
