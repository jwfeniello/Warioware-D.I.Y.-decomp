#include "wwdiy/center.h"
extern SceneCallback gNoCallback;
extern CenterWork *gCenterWork;

/* Last request step of a challenge entry: the mark exists now. */
void FinishChallengeRequests(CenterScene *scene) {
    gCenterWork->store.markExists = 1;
    scene->requestStep = gNoCallback;
}
