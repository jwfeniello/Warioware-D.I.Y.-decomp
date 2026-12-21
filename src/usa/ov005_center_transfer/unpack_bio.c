#include "wwdiy/center.h"
extern SceneCallback gCenterSteps2[];

/* Request step of a Big Name Bio: the file is there; one more step ends the
 * request. */
void UnpackBio(CenterScene *scene) {
    scene->requestStep = gCenterSteps2[CENTER_STEP_FINISH_BIO_REQUESTS - 512];
}
