/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestartEventScript main_0204eca4_usa_UpdateControlCallbacks
#define gEventSceneCallbacks target_020c28d0
#define gNoCallback target_020bfc00
/* NAMES END */
#include "wwdiy/script_commands.h"

#define NO_NEXT_LESSON (-1)
extern "C" SceneCallback gEventSceneCallbacks[], gNoCallback;

/* EVENT_CB_RESTART: the fade before a repeated or a new lesson is over: lets the
 * script run again from the next frame on, with no next lesson chosen yet.
 * `fade` is the fade whose callback this was. */
extern "C" void RestartEventScript(EventScene *scene, SceneFade *fade) {
  fade->done = gNoCallback;
  {
    SceneCallback callback = gEventSceneCallbacks[EVENT_CB_STEP_SCRIPT_6];
    callback.adjust -= SCENE_CALLBACK_ADJUST;
    scene->base.control.step = callback;
  }
  scene->nextLesson = NO_NEXT_LESSON;
}
