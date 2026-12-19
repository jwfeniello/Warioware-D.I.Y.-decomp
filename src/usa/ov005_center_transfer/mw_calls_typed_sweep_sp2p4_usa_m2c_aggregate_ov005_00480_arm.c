/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepStoreGameRequest ov005_021f6368_usa_m2c_sweep_sp2p4_aggregate
#define RequestStoreGame target_021f60fc
#define gNoCallback target_020bfc00
#define GetTransferContext_020263b8 target_020263b8
#define Transfer_RequestOperationBEnabled target_020266e4
/* NAMES END */
#include "wwdiy/center.h"
void target_021f2db0(); /* StepStoreDownload */
extern SceneCallback gNoCallback;
extern SceneCallback gCenterSteps[];
extern int RequestStoreGame();
extern CenterWork *gCenterWork;
int GetTransferContext_020263b8();
int Transfer_RequestOperationBEnabled();

/* First request step of receiving a game from the store: lets a running
 * list download end, then asks for the game (RequestStoreGame). */
void StepStoreGameRequest(CenterScene *scene) {
    int unavailable;

    target_021f2db0(scene, 1);
    if (gCenterWork->store.loading != 0) {
        return;
    }
    if (Transfer_RequestOperationBEnabled(GetTransferContext_020263b8(), 1) == 0) {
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
