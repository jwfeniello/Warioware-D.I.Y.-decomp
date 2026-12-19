/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LeaveStoreShelf ov005_021f5f18_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define LeaveStoreShelfOffline ov005_021f5f64_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define PressSkipStoreTry ov005_021f66bc_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define StartCenterFadeOut target_0220276c_a1051944562
#define SetCenterStep target_021fc004_a1051944562
#define gNoCallback target_020bfc00
/* NAMES END */
#include "wwdiy/center.h"
extern SceneCallback gNoCallback;
extern SceneCallback gCenterStepReturnToStoreMenuFromShelf;
extern SceneCallback gCenterStepShowWfcMenuAfterStoreShelf;
extern SceneCallback gCenterStepOpenStorePlacement;
extern CenterWork *gCenterWork;
/* StartCenterFadeOut(scene, done, fast, top, bottom) fades the
 * screens out and calls `done`. */

/* Leaves the store's shelves for its menu. */
void LeaveStoreShelf(CenterScene *scene) {
    extern void SetCenterStep();
    extern void StartCenterFadeOut();
    int bottomScreen;
    int topScreen;

    topScreen = 0;
    bottomScreen = 1;
    StartCenterFadeOut(scene, gCenterStepReturnToStoreMenuFromShelf, 1U, topScreen, bottomScreen);
    SetCenterStep(scene, 0, gNoCallback);
}

/* The connection was lost on the store's shelves: forgets the running
 * download and leaves the store. */
void LeaveStoreShelfOffline(CenterScene *scene) {
    extern void SetCenterStep();
    extern void StartCenterFadeOut();
    int bottomScreen;
    int topScreen;
    CenterStore *store;

    store = &gCenterWork->store;
    if (store->loading != 0) {
        store->loading = 0U;
    }
    topScreen = 1;
    bottomScreen = 1;
    StartCenterFadeOut(scene, gCenterStepShowWfcMenuAfterStoreShelf, 1U, topScreen, bottomScreen);
    SetCenterStep(scene, 0, gNoCallback);
}

/* "Try this out?" for a game from the store, answered with no: goes on to
 * putting it on the shelf. */
void PressSkipStoreTry(CenterScene *scene) {
    extern void SetCenterStep();
    extern void StartCenterFadeOut();
    int bottomScreen;
    int topScreen;

    topScreen = 0;
    bottomScreen = 1;
    StartCenterFadeOut(scene, gCenterStepOpenStorePlacement, 1U, topScreen, bottomScreen);
    SetCenterStep(scene, 0, gNoCallback);
}
