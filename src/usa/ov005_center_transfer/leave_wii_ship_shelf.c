#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback gCenterStepStartLeavingWiiShelf;
extern void SetCenterStep(CenterScene *scene, int set, SceneCallback step);
extern void StartLinkStep(CenterScene *scene, SceneCallback step);
extern void StartCenterFadeOut(CenterScene *scene, SceneCallback done, int slow, int top, int touch);
#define kStartLeavingWiiShelf gCenterStepStartLeavingWiiShelf  /* 021e97b8 */
int CheckCommandSent(CenterScene *scene);

/* "Back" on the shipping shelf: closes the case and fades the touch screen
 * out, then the Wii menu. Does nothing while CheckCommandSent says
 * no. */
void LeaveWiiShipShelf(CenterScene *scene) {
    if (CheckCommandSent(scene) != 0) {
        ShowCase(scene, 0, 0, 0);
        StartCenterFadeOut(scene, gNoCallback, 1U, 0, 1);
        SetCenterStep(scene, 0, gNoCallback);
        StopWatchingLink(scene);
        StartLinkStep(scene, kStartLeavingWiiShelf);
    }
}
