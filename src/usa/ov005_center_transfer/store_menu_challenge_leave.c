#include "wwdiy/center.h"
extern SceneCallback gNoCallback;
extern SceneCallback gCenterStepShowWfcMenuAfterStore;
extern SceneCallback gCenterStepShowWfcMenuAfterChallenge;
extern SceneCallback gCenterStepOpenChallengeNotice;
extern SceneCallback gCenterStepReturnToStoreMenuFromChallenge;
/* StartCenterFadeOut(scene, done, fast, top, bottom) fades the
 * screens out and calls `done`. */

/* The connection was lost in the store's menu: leaves the store. */
void LeaveStoreMenuOffline(CenterScene *scene) {
    extern void SetCenterStep();
    extern void StartCenterFadeOut();
    int bottomScreen;
    int topScreen;

    topScreen = 1;
    bottomScreen = 1;
    StartCenterFadeOut(scene, gCenterStepShowWfcMenuAfterStore, 1U, topScreen, bottomScreen);
    SetCenterStep(scene, 0, gNoCallback);
}

/* Leaves the store for the Nintendo WFC menu. */
void LeaveStore(CenterScene *scene) {
    extern void SetCenterStep();
    extern void StartCenterFadeOut();
    int bottomScreen;
    int topScreen;

    topScreen = 1;
    bottomScreen = 1;
    StartCenterFadeOut(scene, gCenterStepShowWfcMenuAfterStore, 1U, topScreen, bottomScreen);
    SetCenterStep(scene, 0, gNoCallback);
}

/* The back button of the challenge's page: to the store's menu. */
void PressChallengeBack(CenterScene *scene) {
    extern void SetCenterStep();
    extern void StartCenterFadeOut();
    int bottomScreen;
    int topScreen;

    topScreen = 0;
    bottomScreen = 1;
    StartCenterFadeOut(scene, gCenterStepReturnToStoreMenuFromChallenge, 1U, topScreen, bottomScreen);
    SetCenterStep(scene, 0, gNoCallback);
}

/* "Enter" on the challenge's page: to the entry notice. */
void PressChallengeEnter(CenterScene *scene) {
    extern void SetCenterStep();
    extern void StartCenterFadeOut();
    int bottomScreen;
    int topScreen;

    topScreen = 0;
    bottomScreen = 1;
    StartCenterFadeOut(scene, gCenterStepOpenChallengeNotice, 1U, topScreen, bottomScreen);
    SetCenterStep(scene, 0, gNoCallback);
}

/* The connection was lost on the challenge's page: leaves the store. */
void LeaveChallengeOffline(CenterScene *scene) {
    extern void SetCenterStep();
    extern void StartCenterFadeOut();
    int bottomScreen;
    int topScreen;

    topScreen = 1;
    bottomScreen = 1;
    StartCenterFadeOut(scene, gCenterStepShowWfcMenuAfterChallenge, 1U, topScreen, bottomScreen);
    SetCenterStep(scene, 0, gNoCallback);
}
