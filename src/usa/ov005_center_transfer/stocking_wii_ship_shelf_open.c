#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback gCenterStepShowStockingShelf;
extern SceneCallback gCenterStepStartWiiShelf;
extern void SetCenterStep(CenterScene *scene, int set, SceneCallback step);
extern void StartCenterFadeOut(CenterScene *scene, SceneCallback done, int slow, int top, int touch);
extern void StartLinkStep(CenterScene *scene, SceneCallback step);
#define kShowStockingShelf gCenterStepShowStockingShelf  /* 021e7d68 */
#define kStartWiiShelf gCenterStepStartWiiShelf  /* 021e887c */

/* "Transmitting..." has closed, the product is here: fades to the shelf. */
void OpenStockingShelf(CenterScene *scene) {
    StartCenterFadeOut(scene, kShowStockingShelf, 1U, 1, 1);
    SetCenterStep(scene, 0, gNoCallback);
}

/* The card "Ship" of the Wii menu: fades the touch screen out; the step
 * then opens the shelf. */
void OpenWiiShipShelf(CenterScene *scene) {
    StopWatchingLink(scene);
    StartCenterFadeOut(scene, gNoCallback, 1U, 0, 1);
    SetCenterStep(scene, 0, gNoCallback);
    StartLinkStep(scene, kStartWiiShelf);
}
