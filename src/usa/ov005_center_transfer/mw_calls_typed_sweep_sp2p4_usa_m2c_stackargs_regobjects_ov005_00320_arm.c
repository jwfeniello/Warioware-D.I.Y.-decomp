/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LeaveCratePage ov005_021ee190_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define LeaveCrateOffline ov005_021ee20c_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define PressSkipCrateTry ov005_021eec1c_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define StartCenterFadeOut target_0220276c_a1051944562
#define SetCenterStep target_021fc004_a1051944562
#define gNoCallback target_020bfc00
#define ShowCase target_02201e48
#define UpdateNote target_02202f1c
/* NAMES END */
#include "wwdiy/center.h"
extern SceneCallback gNoCallback;
extern SceneCallback gCenterStepReturnToCrateChoice;
extern SceneCallback gCenterStepShowWfcMenuAfterCrate_2;
extern SceneCallback gCenterStepOpenCratePlacement;
void ShowCase(CenterScene *, int open, int hideAtOnce, unsigned int type);
void UpdateNote(CenterScene *, int);
/* StartCenterFadeOut(scene, done, fast, top, bottom) fades the
 * screens out and calls `done`. */

/* Leaves the open crate with a fade, back to the friends' list or to the
 * choice of the owner. */
void LeaveCratePage(CenterScene *scene) {
    extern void SetCenterStep();
    extern void StartCenterFadeOut();
    int bottomScreen;
    int topScreen;

    ShowCase(scene, 0, 0, 0U);
    UpdateNote(scene, 0);
    topScreen = 0;
    bottomScreen = 1;
    StartCenterFadeOut(scene, gCenterStepReturnToCrateChoice, 1U, topScreen, bottomScreen);
    SetCenterStep(scene, 0, gNoCallback);
    scene->root.flags = (unsigned char)(scene->root.flags | SCENE_CONTROL_LOCKED);
}

/* The connection was lost in an open crate: fades both screens out and
 * shows the Nintendo WFC menu. */
void LeaveCrateOffline(CenterScene *scene) {
    extern void SetCenterStep();
    extern void StartCenterFadeOut();
    int bottomScreen;
    int topScreen;

    topScreen = 1;
    bottomScreen = 1;
    StartCenterFadeOut(scene, gCenterStepShowWfcMenuAfterCrate_2, 1U, topScreen, bottomScreen);
    SetCenterStep(scene, 0, gNoCallback);
    scene->root.flags = (unsigned char)(scene->root.flags | SCENE_CONTROL_LOCKED);
}

/* "Try this out?" answered with no: goes on to putting the received product
 * on the shelf. */
void PressSkipCrateTry(CenterScene *scene) {
    extern void SetCenterStep();
    extern void StartCenterFadeOut();
    int bottomScreen;
    int topScreen;

    topScreen = 0;
    bottomScreen = 1;
    StartCenterFadeOut(scene, gCenterStepOpenCratePlacement, 1U, topScreen, bottomScreen);
    SetCenterStep(scene, 0, gNoCallback);
}
