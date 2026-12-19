/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LeaveCrateOwnerOffline ov005_021eba90_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define LeaveCrateOwnerPage ov005_021ec87c_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define SetCenterStep target_021fc004_a1051944562
#define StartCenterFadeOut target_0220276c_a1051944562
#define gCenterStepReturnToWfcMenu target_02205a08
#define gNoCallback target_020bfc00
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback gCenterStepReturnToWfcMenu;
extern void SetCenterStep(CenterScene *scene, int set, SceneCallback step);
extern void StartCenterFadeOut(CenterScene *scene, SceneCallback done, int slow, int top, int touch);
#define kReturnToWfcMenu gCenterStepReturnToWfcMenu  /* 021ec8c4 */

/* Two copies: fade out and return to the Wi-Fi menu. */

void LeaveCrateOwnerOffline(CenterScene *scene) {
    StartCenterFadeOut(scene, kReturnToWfcMenu, 1U, 1, 1);
    SetCenterStep(scene, 0, gNoCallback);
}

/* "Back" there does the same. */
void LeaveCrateOwnerPage(CenterScene *scene) {
    StartCenterFadeOut(scene, kReturnToWfcMenu, 1U, 1, 1);
    SetCenterStep(scene, 0, gNoCallback);
}
