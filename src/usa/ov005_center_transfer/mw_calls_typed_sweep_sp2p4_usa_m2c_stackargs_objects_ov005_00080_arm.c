/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartCatalogSwap ov005_021e5400_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define WaitForConnectionEnd ov005_021e5c5c_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define gCenterStepSwapGameCatalogs target_02205590
#define gCenterStepReturnAfterConnectionEnd target_02206040
#define StartLinkStep target_021fc26c
#define StartPlainStep target_021fc0dc
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback gCenterStepSwapGameCatalogs;
extern SceneCallback gCenterStepReturnAfterConnectionEnd;
#define kSwapGameCatalogs gCenterStepSwapGameCatalogs  /* 021e5418 */
#define kReturnAfterConnectionEnd gCenterStepReturnAfterConnectionEnd  /* 021e5c74 */

/* A partner is connected (the partner list): swaps the catalogs. */
void StartCatalogSwap(CenterScene *scene) {
    StartLinkStep(scene, kSwapGameCatalogs);
}

/* Faded out: once nothing else runs, the first menu. */
void WaitForConnectionEnd(CenterScene *scene) {
    StartPlainStep(scene, kReturnAfterConnectionEnd);
}
