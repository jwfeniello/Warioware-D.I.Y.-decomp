#include "wwdiy/center_exchange.h"
#include "wwdiy/decls/ov005_center_transfer.h"
class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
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
