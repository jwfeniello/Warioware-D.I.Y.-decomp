#include "wwdiy/center.h"
extern "C" {
extern SceneCallback gCenterSteps[], gCenterStepResumeStoreMenu;
void StartWifiDialogue(CenterScene *, SceneCallback resume, SceneCallback done, int);
}

/* The back button of the store's menu: closes the services and leaves
 * (LeaveStore); when that fails the menu goes on. */
extern "C" void PressStoreMenuBack(CenterScene *scene) {
    StartWifiDialogue(scene, gCenterStepResumeStoreMenu, gCenterSteps[CENTER_STEP_LEAVE_STORE], 2);
}
