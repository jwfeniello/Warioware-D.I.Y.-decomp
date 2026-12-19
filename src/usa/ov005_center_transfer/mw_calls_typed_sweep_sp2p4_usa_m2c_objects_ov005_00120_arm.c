/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FadeBackToShelf ov005_021e7a48_usa_m2c_objects_sweep_sp2p4_both
#define gCenterStepStartReturnToShelf target_02205eb0
#define FadeFromShelf target_021e67f0
#define gNoCallback target_020bfc00
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback gCenterStepStartReturnToShelf;
#define kStartReturnToShelf gCenterStepStartReturnToShelf  /* 021e7a80 */
extern int FadeFromShelf();

/* A request was answered: fades, then shows the shelf (or the box choice)
 * that was open before. */
void FadeBackToShelf(CenterScene *scene) {
    FadeFromShelf(scene, kStartReturnToShelf);
    scene->requestStep = gNoCallback;
}
