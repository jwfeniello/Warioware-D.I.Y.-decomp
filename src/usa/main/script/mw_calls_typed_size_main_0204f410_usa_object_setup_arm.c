/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetEventNextLesson main_0204f410_usa_object_setup
/* NAMES END */
#include "wwdiy/event_script.h"

struct CallbackWords { int function, adjust; };
extern unsigned char gEventSceneCallbacks[];
#define CALLBACK_WORD(index, word) (*(int *)(gEventSceneCallbacks + (index) * 8 + (word) * 4))
#define NO_NEXT_LESSON (-1)

/* The script of the tutorial stage has ended (EndTutorialScript): stores
 * the lesson that follows and sets the scene's next step: without one it
 * leaves (EVENT_CB_STEP_SCRIPT_0), else it saves the progress first
 * (EVENT_CB_SAVE_PROGRESS). */
void SetEventNextLesson(EventScene *scene, int nextLesson) {
    struct CallbackWords leave, save;

    scene->nextLesson = nextLesson;
    if (nextLesson == NO_NEXT_LESSON) {
        leave.function = CALLBACK_WORD(EVENT_CB_STEP_SCRIPT_0, 0);
        leave.adjust = CALLBACK_WORD(EVENT_CB_STEP_SCRIPT_0, 1) - SCENE_CALLBACK_ADJUST;
        *(struct CallbackWords *)&scene->base.control.step = leave;
    } else {
        save.function = CALLBACK_WORD(EVENT_CB_SAVE_PROGRESS, 0);
        save.adjust = CALLBACK_WORD(EVENT_CB_SAVE_PROGRESS, 1) - SCENE_CALLBACK_ADJUST;
        *(struct CallbackWords *)&scene->base.control.step = save;
    }
}
