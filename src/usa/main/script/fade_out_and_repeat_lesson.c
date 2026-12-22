#include "wwdiy/event_script.h"
#include "wwdiy/decls/main_display.h"

extern int gSound, gMessageBank;
extern unsigned char gEventSceneCallbacks[];
extern int StopMusic(), FreeMessageBank();
#define EVENT_MESSAGE_BANK 0x19
#define CALLBACK_WORD(index, word) (*(int *)(gEventSceneCallbacks + (index) * 8 + (word) * 4))

/* EVENT_CB_FADE_AND_REPEAT: frees the message bank, fades the tutorial
 * stage and its music out in 16 frames and then restarts it with the same
 * lesson (EVENT_CB_RESTART). */
void FadeOutAndRepeatLesson(EventScene *scene, void *control) {
    struct CallbackWords { int function, adjust; } done;

    FreeMessageBank(&gMessageBank, EVENT_MESSAGE_BANK);
    StartDisplayFade(&scene->fade, SCENE_FADE_OUT, 16, 1, 1);
    done.function = CALLBACK_WORD(EVENT_CB_RESTART, 0);
    done.adjust = CALLBACK_WORD(EVENT_CB_RESTART, 1) - SCENE_CALLBACK_ADJUST;
    *(struct CallbackWords *)&scene->fade.done = done;
    StopMusic(&gSound, 16);
}
