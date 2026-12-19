/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StopStepAndLock ov005_021fc6c4_usa_native_null
#define SetCenterStep target_021fc004
#define CanRunStep target_021fc1d8
/* NAMES END */
#include "wwdiy/center_exchange.h"
class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
extern "C" int SetCenterStep(...);
extern "C" int CanRunStep(...);

/* Clears the step and locks the controls, before another step takes over.
 * Returns 1, having done nothing, while a change of page is waiting. */
extern "C" int StopStepAndLock(CenterScene *scene) {
    if ((scene->stepSet != 0) && (CanRunStep(scene) == 0)) {
        return 1;
    }
    SetCenterStep(scene, 0, static_cast<Callback>(0));
    scene->root.flags = (unsigned char) (scene->root.flags | SCENE_CONTROL_LOCKED);
    return 0;
}
