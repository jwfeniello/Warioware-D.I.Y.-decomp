/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FadeOutAndLeaveEvent main_0204eb08_usa_point_sound
#define gSound target_020ca010
#define ResetMenuSoundState target_02005f8c
#define StartDisplayFade target_02012198
/* NAMES END */
#include "wwdiy/event_script.h"

extern int gSound;
extern unsigned char gEventSceneCallbacks[];
extern int ResetMenuSoundState(), StartDisplayFade();
#define CALLBACK_WORD(index, word) (*(int *)(gEventSceneCallbacks + (index) * 8 + (word) * 4))

/* EVENT_CB_FADE_AND_LEAVE: fades the tutorial stage and its music out in
 * 16 frames and then goes back to the screen below
 * (EVENT_CB_LEAVE_AFTER_FADE). */
void FadeOutAndLeaveEvent(EventScene *scene, void *control) {
    struct CallbackWords { int function, adjust; } done;

    StartDisplayFade(&scene->fade, SCENE_FADE_OUT, 16, 1, 1);
    done.function = CALLBACK_WORD(EVENT_CB_LEAVE_AFTER_FADE, 0);
    done.adjust = CALLBACK_WORD(EVENT_CB_LEAVE_AFTER_FADE, 1) - SCENE_CALLBACK_ADJUST;
    *(struct CallbackWords *)&scene->fade.done = done;
    ResetMenuSoundState(&gSound, 16);
}
