#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback gCenterStepReopenWirelessNotice;
extern void SetCenterStep(CenterScene *scene, int set, SceneCallback step);
extern void StartCenterFadeOut(CenterScene *scene, SceneCallback done, int slow, int top, int touch);
#define kReopenWirelessNotice gCenterStepReopenWirelessNotice  /* 021e413c */

/* The button "Wireless Communication Notice": fades to the notice. */
void OpenWirelessNotice(CenterScene *scene) {
    StartCenterFadeOut(scene, kReopenWirelessNotice, 1U, 0, 1);
    SetCenterStep(scene, 0, gNoCallback);
}
