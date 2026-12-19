/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishCatalogSwap ov005_021e5530_usa_m2c_consensus_sweep_sp2p4_aggregate
#define AreHandlesDone target_021fe940
#define gNoCallback target_020bfc00
/* NAMES END */
#include "wwdiy/center_calls.h"

/* Step: the last catalog has gone both ways; without a step the waiting
 * window closes. */
void FinishCatalogSwap(CenterScene *scene) {
    if (AreHandlesDone(scene, 0, 1, 1) == 0) {
        return;
    }
    scene->requestStep = gNoCallback;
}
