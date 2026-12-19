/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenWiiStockingShelf ov005_021e8e90_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define StopWiiShipping ov005_021e966c_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define SetCenterStep target_021fc004_a1051944562
#define StartCenterFadeOut target_0220276c_a1051944562
#define gCenterStepShowWiiStockingShelfPage target_022063b0
#define gCenterStepStartReturnAfterWiiLoss target_022054f0
#define gNoCallback target_020bfc00
#define ShowCase target_02201e48
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback gCenterStepShowWiiStockingShelfPage;
extern SceneCallback gCenterStepStartReturnAfterWiiLoss;
extern void SetCenterStep(CenterScene *scene, int set, SceneCallback step);
extern void StartCenterFadeOut(CenterScene *scene, SceneCallback done, int slow, int top, int touch);
#define kShowWiiStockingShelfPage gCenterStepShowWiiStockingShelfPage  /* 021e8ed8 */
#define kStartReturnAfterWiiLoss gCenterStepStartReturnAfterWiiLoss  /* 021e96c8 */

/* "Transmitting..." has closed: fades to the shelf for the Wii's product. */
void OpenWiiStockingShelf(CenterScene *scene) {
    StartCenterFadeOut(scene, kShowWiiStockingShelfPage, 1U, 1, 1);
    SetCenterStep(scene, 0, gNoCallback);
}

/* Link guard while shipping to the Wii: fades out, then the first menu. */
void StopWiiShipping(CenterScene *scene) {
    ShowCase(scene, 0, 0, 0);
    StartCenterFadeOut(scene, kStartReturnAfterWiiLoss, 1U, 1, 1);
    SetCenterStep(scene, 0, gNoCallback);
}
