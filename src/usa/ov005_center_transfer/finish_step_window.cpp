#include "wwdiy/center_exchange.h"
#include "wwdiy/decls/main_system.h"
#include "wwdiy/decls/ov005_center_transfer.h"
class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
extern "C" int CancelPromptWindow(...);
extern "C" int IsWindowOpen(...);       /* the window is open */
extern "C" int IsWindowClosed(...);     /* the window is closed */

/* The end of a step with a waiting window: once requestStep is cleared, closes
 * the window (it stays at least a second) and then clears the step. */
extern "C" void FinishStepWindow(CenterScene *scene) {
    int wait;

    if (scene->requestStep.function != 0) {
        return;
    }
    wait = 0;
    if (IsWindowOpen(scene) != 0) {
        if (scene->timer < CENTER_WINDOW_FRAMES) {
            wait = 1;
        } else {
            CancelPromptWindow((int) scene);
            StopSoundEffect(scene->soundA, 0xF);
        }
    } else if (IsWindowClosed(scene) == 0) {
        wait = 1;
    }
    if (wait != 0) {
        return;
    }
    SetCenterStep(scene, 0, static_cast<Callback>(0));
}
