/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressStoreMenuOk ov005_021f14ec_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open_s
#define gNoCallback target_020bfc00
#define SetCenterStep target_021fc004_a1051944562
#define StartCenterFadeOut target_0220276c_a1051944562
/* NAMES END */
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
