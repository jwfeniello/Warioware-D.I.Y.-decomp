#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback gCenterStepReturnToWfcMenu;
extern void SetCenterStep(CenterScene *scene, int set, SceneCallback step);
extern void StartCenterFadeOut(CenterScene *scene, SceneCallback done, int slow, int top, int touch);
#define kReturnToWfcMenu gCenterStepReturnToWfcMenu  /* 021ec8c4 */

/* Two copies: fade out and return to the Wi-Fi menu. */

void LeaveCrateOwnerOffline(CenterScene *scene) {
    StartCenterFadeOut(scene, kReturnToWfcMenu, 1U, 1, 1);
    SetCenterStep(scene, 0, gNoCallback);
}

/* "Back" there does the same. */
void LeaveCrateOwnerPage(CenterScene *scene) {
    StartCenterFadeOut(scene, kReturnToWfcMenu, 1U, 1, 1);
    SetCenterStep(scene, 0, gNoCallback);
}
