#include "wwdiy/center.h"
extern SceneCallback gNoCallback;
extern SceneCallback gCenterStepOpenStoreChoice;

/* OK in the store's menu: opens the choice (OpenStoreChoice) with a fade. */
void PressStoreMenuOk(CenterScene *scene) {
    extern void SetCenterStep();
    extern void StartCenterFadeOut();
    int bottomScreen;
    int topScreen;
    int choice;

    choice = scene->storeChoice;
    if ((choice != 0) && (choice != 1)) {
        return;
    }
    topScreen = 0;
    bottomScreen = 1;
    StartCenterFadeOut(scene, gCenterStepOpenStoreChoice, 1U, topScreen, bottomScreen);
    SetCenterStep(scene, 0, gNoCallback);
}
