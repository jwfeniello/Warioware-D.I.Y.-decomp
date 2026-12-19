/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FadeOutAndStartNextLesson main_0204eb70_usa_point_sound
#define gSound target_020ca010
#define gMessageBank target_021a2760
#define ResetMenuSoundState target_02005f8c
#define StartDisplayFade target_02012198
#define FreeMessageBank target_0200c390
/* NAMES END */
#include "wwdiy/event_script.h"

extern int gSound, gMessageBank;
extern unsigned char gEventSceneCallbacks[];
extern int ResetMenuSoundState(), StartDisplayFade(), FreeMessageBank();
#define EVENT_MESSAGE_BANK 0x19
#define CALLBACK_WORD(index, word) (*(int *)(gEventSceneCallbacks + (index) * 8 + (word) * 4))

/* EVENT_CB_FADE_AND_CONTINUE: frees the message bank, fades the tutorial
 * stage and its music out in 16 frames and then starts the next lesson of
 * the series (EVENT_CB_START_NEXT_LESSON). */
void FadeOutAndStartNextLesson(EventScene *scene, void *control) {
    struct CallbackWords { int function, adjust; } done;

    FreeMessageBank(&gMessageBank, EVENT_MESSAGE_BANK);
    StartDisplayFade(&scene->fade, SCENE_FADE_OUT, 16, 1, 1);
    done.function = CALLBACK_WORD(EVENT_CB_START_NEXT_LESSON, 0);
    done.adjust = CALLBACK_WORD(EVENT_CB_START_NEXT_LESSON, 1) - SCENE_CALLBACK_ADJUST;
    *(struct CallbackWords *)&scene->fade.done = done;
    ResetMenuSoundState(&gSound, 16);
}
