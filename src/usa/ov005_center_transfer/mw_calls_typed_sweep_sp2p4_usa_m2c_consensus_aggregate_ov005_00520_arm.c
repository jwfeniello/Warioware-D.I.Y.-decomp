/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UnpackBio ov005_021f684c_usa_m2c_consensus_sweep_sp2p4_aggregate
/* NAMES END */
#include "wwdiy/center.h"
extern SceneCallback gCenterSteps2[];

/* Request step of a Big Name Bio: the file is there; one more step ends the
 * request. */
void UnpackBio(CenterScene *scene) {
    scene->requestStep = gCenterSteps2[CENTER_STEP_FINISH_BIO_REQUESTS - 512];
}
