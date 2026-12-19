/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LeaveStoreMenuOffline ov005_021f142c_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define LeaveStore ov005_021f1768_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define PressChallengeBack ov005_021f1aac_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define PressChallengeEnter ov005_021f1af8_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define LeaveChallengeOffline ov005_021f1b44_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define StartCenterFadeOut target_0220276c_a1051944562
#define SetCenterStep target_021fc004_a1051944562
#define gNoCallback target_020bfc00
/* NAMES END */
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
