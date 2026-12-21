#include "wwdiy/center.h"
void target_021f2db0(); /* StepStoreDownload */
extern SceneCallback gNoCallback;
extern SceneCallback gCenterSteps[];
extern int RequestStoreGame();
extern CenterWork *gCenterWork;
int GetTransferHolder();
int Transfer_RequestOperationBEnabled();

/* First request step of receiving a game from the store: lets a running
 * list download end, then asks for the game (RequestStoreGame). */
void StepStoreGameRequest(CenterScene *scene) {
    int unavailable;

    target_021f2db0(scene, 1);
    if (gCenterWork->store.loading != 0) {
        return;
    }
    if (Transfer_RequestOperationBEnabled(GetTransferHolder(), 1) == 0) {
        unavailable = 1;
    } else {
        unavailable = 0;
    }
    if (unavailable != 0) {
        return;
    }
    if (RequestStoreGame(scene) != 0) {
        scene->requestStep = gCenterSteps[CENTER_STEP_UNPACK_STORE_GAME];
        return;
    }
    gCenterWork->failed = 1;
    scene->requestStep = gNoCallback;
}
