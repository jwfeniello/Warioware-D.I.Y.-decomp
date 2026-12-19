/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressShelfBack ov005_021f9f98_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define FadeOutThenRunThen2570 ov005_021fa3e0_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define SetCenterStep target_021fc004_a1051944562
#define StartCenterFadeOut target_0220276c_a1051944562
#define gNoCallback target_020bfc00
#define ShowCase target_02201e48
#define PressShelfBack_data_022051e8 target_022051e8
#define FadeOutThenRunThen2570_data_02205878 target_02205878
/* NAMES END */
#include "wwdiy/center_exchange.h"

/* Entries of the callback table, by number. */
#define gStep73StartLeaveShelf PressShelfBack_data_022051e8
#define gStep283RunShelfThen2570 FadeOutThenRunThen2570_data_02205878
extern SceneCallback gNoCallback;
extern SceneCallback gStep73StartLeaveShelf;
extern SceneCallback gStep283RunShelfThen2570;
void ShowCase(CenterScene *, int show, int atOnce, unsigned source);

/* Back on the shelf page: slides the case away and fades out - the touch
 * screen, and the top screen too while a delivery is shown on it - before the
 * page's onShelfBack runs. `atOnce` is not used. */
void PressShelfBack(CenterScene *scene, int atOnce) {
    extern void SetCenterStep();
    extern void StartCenterFadeOut();
    int touchScreen;
    int topScreen;

    ShowCase(scene, 0, 0, 0U);
    topScreen = (int) scene->deliveryShown;
    touchScreen = 1;
    StartCenterFadeOut(scene, gStep73StartLeaveShelf, 1U, topScreen, touchScreen);
    SetCenterStep(scene, 0, gNoCallback);
}

/* Fades both screens out; then onPicked2 runs. */
void FadeOutThenRunThen2570(CenterScene *scene) {
    extern void SetCenterStep();
    extern void StartCenterFadeOut();
    int touchScreen;
    int topScreen;

    topScreen = 1;
    touchScreen = 1;
    StartCenterFadeOut(scene, gStep283RunShelfThen2570, 1U, topScreen, touchScreen);
    SetCenterStep(scene, 0, gNoCallback);
}
