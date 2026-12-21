#include "wwdiy/center.h"
void SetPage();
void HideFooterButtons();
void StartCenterFadeIn();
extern SceneCallback gNoCallback;
extern SceneCallback gCenterStepShowWfcMenu_4;

/* Behind the dark screen: from the store back to the Nintendo WFC menu. */
void ShowWfcMenuAfterStore(CenterScene *scene) {
    StartCenterFadeIn(scene, gNoCallback);
    HideFooterButtons(scene);
    SetPage(scene, gCenterStepShowWfcMenu_4, 0);
}
