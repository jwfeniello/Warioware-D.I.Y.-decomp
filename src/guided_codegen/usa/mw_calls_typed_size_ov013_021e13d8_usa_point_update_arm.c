/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FadeOutRecordHome ov013_021e13d8_usa_point_update
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
/* NAMES END */
#include "wwdiy/record_home.h"

typedef int s32;

extern unsigned char target_020ca010[];  /* probably the menu music player */
extern unsigned char target_0219f010[];
extern SceneCallback gRecordHomeHandlers[];
void ResetMenuSoundState(void *, s32);
void ShowControlWithParams(void *, s32, s32, s32, unsigned char);

/* The scene mode below this screen that keeps the menu music playing. */
#define MUSIC_KEEPING_MODE 3

/* Leaves the screen (HOME_HANDLER_LEAVE_NOW and the end of the quit
 * prompts): fades the screen out, then HOME_HANDLER_LEAVE; fades the menu
 * music out unless the screen below is scene mode 3; clears the busy flag.
 * The loads and stores are volatile, as in the matched source; plain
 * accesses are scheduled differently. */
void FadeOutRecordHome(RecordHome *home) {
    RecordHomeManager *manager;
    s32 top;
    s32 below;

    ShowControlWithParams(&home->fade, RECORD_HOME_FADE_OUT, RECORD_HOME_FADE_FRAMES, 1, 1);
    {
        struct Point { s32 x, y; } point;
        point.x = gRecordHomeHandlers[HOME_HANDLER_LEAVE].function;
        point.y = gRecordHomeHandlers[HOME_HANDLER_LEAVE].adjust - SCENE_CALLBACK_ADJUST;
        *(struct Point *)&((volatile RecordHome *)home)->fade.done = point;
    }
    manager = ((volatile RecordHome *)home)->base.manager;
    top = ((volatile RecordHomeManager *)manager)->depth - 1;
    if (top >= 0) {
        below = ((volatile RecordHomeManager *)manager)->stackModes[top];
    } else {
        below = -1;
    }
    if (below != MUSIC_KEEPING_MODE) {
        ResetMenuSoundState(target_020ca010, HOME_MUSIC_FADE_FRAMES);
    }
    ((volatile unsigned char *)target_0219f010)[HOME_SYSTEM_BUSY] = 0;
}
