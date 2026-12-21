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
