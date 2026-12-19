/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepBioRequest ov005_021f678c_usa_m2c_sweep_sp2p4_aggregate
#define GetTransferContext_020263b8 target_020263b8
#define gNoCallback target_020bfc00
#define Transfer_RequestOperationBEnabled target_020266e4
#define RequestStoreGame target_021f60fc
#define IsWindowOpen target_02202b54
/* NAMES END */
#include "wwdiy/center.h"
void target_021f2db0(); /* StepStoreDownload */
extern SceneCallback gNoCallback;
extern SceneCallback gCenterSteps2[];
extern CenterWork *gCenterWork;
int GetTransferContext_020263b8();
int Transfer_RequestOperationBEnabled();
int RequestStoreGame();
int IsWindowOpen();

/* First request step of a Big Name Bio: lets a running list download end,
 * then downloads the game's file, which has the bio after the game. */
void StepBioRequest(CenterScene *scene) {
    int unavailable;

    target_021f2db0(scene, 1);
    if (gCenterWork->store.loading != 0) {
        return;
    }
    if (IsWindowOpen(scene) == 0) {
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
    GetTransferContext_020263b8();
    if (RequestStoreGame(scene) != 0) {
        scene->requestStep = gCenterSteps2[CENTER_STEP_UNPACK_BIO - 512];
        return;
    }
    gCenterWork->failed = 1;
    scene->requestStep = gNoCallback;
}
