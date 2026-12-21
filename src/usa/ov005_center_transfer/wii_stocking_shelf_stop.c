#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback gCenterStepShowWiiStockingShelfPage;
extern SceneCallback gCenterStepStartReturnAfterWiiLoss;
extern void SetCenterStep(CenterScene *scene, int set, SceneCallback step);
extern void StartCenterFadeOut(CenterScene *scene, SceneCallback done, int slow, int top, int touch);
#define kShowWiiStockingShelfPage gCenterStepShowWiiStockingShelfPage  /* 021e8ed8 */
#define kStartReturnAfterWiiLoss gCenterStepStartReturnAfterWiiLoss  /* 021e96c8 */

/* "Transmitting..." has closed: fades to the shelf for the Wii's product. */
void OpenWiiStockingShelf(CenterScene *scene) {
    StartCenterFadeOut(scene, kShowWiiStockingShelfPage, 1U, 1, 1);
    SetCenterStep(scene, 0, gNoCallback);
}

/* Link guard while shipping to the Wii: fades out, then the first menu. */
void StopWiiShipping(CenterScene *scene) {
    ShowCase(scene, 0, 0, 0);
    StartCenterFadeOut(scene, kStartReturnAfterWiiLoss, 1U, 1, 1);
    SetCenterStep(scene, 0, gNoCallback);
}
