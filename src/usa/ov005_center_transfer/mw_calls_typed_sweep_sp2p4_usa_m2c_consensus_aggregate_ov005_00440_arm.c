/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishChallengeRequests ov005_021f26d8_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
/* NAMES END */
#include "wwdiy/center.h"
extern SceneCallback gNoCallback;
extern CenterWork *gCenterWork;

/* Last request step of a challenge entry: the mark exists now. */
void FinishChallengeRequests(CenterScene *scene) {
    gCenterWork->store.markExists = 1;
    scene->requestStep = gNoCallback;
}
