/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenStockingShelf ov005_021e7d20_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define OpenWiiShipShelf ov005_021e8818_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define SetCenterStep target_021fc004_a1051944562
#define StartCenterFadeOut target_0220276c_a1051944562
#define gNoCallback target_020bfc00
#define gCenterStepShowStockingShelf target_02205e78
#define gCenterStepStartWiiShelf target_02205f60
#define StartLinkStep target_021fc26c_a1051944562
#define StopWatchingLink target_021fff00
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback gCenterStepShowStockingShelf;
extern SceneCallback gCenterStepStartWiiShelf;
extern void SetCenterStep(CenterScene *scene, int set, SceneCallback step);
extern void StartCenterFadeOut(CenterScene *scene, SceneCallback done, int slow, int top, int touch);
extern void StartLinkStep(CenterScene *scene, SceneCallback step);
#define kShowStockingShelf gCenterStepShowStockingShelf  /* 021e7d68 */
#define kStartWiiShelf gCenterStepStartWiiShelf  /* 021e887c */

/* "Transmitting..." has closed, the product is here: fades to the shelf. */
void OpenStockingShelf(CenterScene *scene) {
    StartCenterFadeOut(scene, kShowStockingShelf, 1U, 1, 1);
    SetCenterStep(scene, 0, gNoCallback);
}

/* The card "Ship" of the Wii menu: fades the touch screen out; the step
 * then opens the shelf. */
void OpenWiiShipShelf(CenterScene *scene) {
    StopWatchingLink(scene);
    StartCenterFadeOut(scene, gNoCallback, 1U, 0, 1);
    SetCenterStep(scene, 0, gNoCallback);
    StartLinkStep(scene, kStartWiiShelf);
}
