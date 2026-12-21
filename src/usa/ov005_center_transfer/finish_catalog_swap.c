#include "wwdiy/center_calls.h"

/* Step: the last catalog has gone both ways; without a step the waiting
 * window closes. */
void FinishCatalogSwap(CenterScene *scene) {
    if (AreHandlesDone(scene, 0, 1, 1) == 0) {
        return;
    }
    scene->requestStep = gNoCallback;
}
