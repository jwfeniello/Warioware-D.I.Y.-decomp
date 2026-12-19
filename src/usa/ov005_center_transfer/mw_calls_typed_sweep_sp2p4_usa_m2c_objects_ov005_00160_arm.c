/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LeaveStockingShelf ov005_021e840c_usa_m2c_objects_sweep_sp2p4_args
#define ReturnToConnectMenuFromWii ov005_021e87f8_usa_m2c_objects_sweep_sp2p4_args
#define ShowWiiShipShelfPage ov005_021e88b8_usa_m2c_objects_sweep_sp2p4_args
#define gCenterStepReturnAfterStocking target_02205de8
#define gCenterStepShowConnectMenu target_02205248
#define gCenterStepShowWiiShipShelf target_02206020
#define FadeFromShelf target_021e67f0
#define gNoCallback target_020bfc00
#define SlideToPage target_021fbd50
#define CanRunStep target_021fc1d8
#define IsScreenDark target_022028b8
#define SetCenterStep target_021fc004
#define HideFooterButtons target_0220193c
#define SetPage target_021fbcd8
#define StartCenterFadeIn target_02202800
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback gCenterStepReturnAfterStocking;
extern SceneCallback gCenterStepShowConnectMenu;
extern SceneCallback gCenterStepShowWiiShipShelf;
#define kReturnAfterStocking gCenterStepReturnAfterStocking  /* 021e8424 */
#define kShowConnectMenu gCenterStepShowConnectMenu  /* 021e4690 */
#define kShowWiiShipShelf gCenterStepShowWiiShipShelf  /* 021e9420 */
int FadeFromShelf();

/* "OK" after stocking: fades, then back to the exchange. */
void LeaveStockingShelf(CenterScene *scene) {
    FadeFromShelf(scene, kReturnAfterStocking);
}

/* The connection with the Wii has ended: slides to the first menu. */
void ReturnToConnectMenuFromWii(CenterScene *scene) {
    SlideToPage(scene, 0, kShowConnectMenu, 0);
}

/* The touch screen is dark: the shelf for shipping to the Wii. */
void ShowWiiShipShelfPage(CenterScene *scene) {
    if (CanRunStep(scene) == 0) {
        return;
    }
    if (IsScreenDark(scene) == 0) {
        return;
    }
    SetCenterStep(scene, 0, gNoCallback);
    scene->root.flags &= ~SCENE_CONTROL_LOCKED;
    HideFooterButtons(scene);
    SetPage(scene, kShowWiiShipShelf, 1);
    StartCenterFadeIn(scene, gNoCallback);
}
