/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LeaveWiiShipShelf ov005_021e9730_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open_s
#define CheckCommandSent target_021ff718
#define gCenterStepStartLeavingWiiShelf target_02205c90
#define SetCenterStep target_021fc004_a1051944562
#define StartLinkStep target_021fc26c_a1051944562
#define StartCenterFadeOut target_0220276c_a1051944562
#define gNoCallback target_020bfc00
#define ShowCase target_02201e48
#define StopWatchingLink target_021fff00
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback gCenterStepStartLeavingWiiShelf;
extern void SetCenterStep(CenterScene *scene, int set, SceneCallback step);
extern void StartLinkStep(CenterScene *scene, SceneCallback step);
extern void StartCenterFadeOut(CenterScene *scene, SceneCallback done, int slow, int top, int touch);
#define kStartLeavingWiiShelf gCenterStepStartLeavingWiiShelf  /* 021e97b8 */
int CheckCommandSent(CenterScene *scene);

/* "Back" on the shipping shelf: closes the case and fades the touch screen
 * out, then the Wii menu. Does nothing while CheckCommandSent says
 * no. */
void LeaveWiiShipShelf(CenterScene *scene) {
    if (CheckCommandSent(scene) != 0) {
        ShowCase(scene, 0, 0, 0);
        StartCenterFadeOut(scene, gNoCallback, 1U, 0, 1);
        SetCenterStep(scene, 0, gNoCallback);
        StopWatchingLink(scene);
        StartLinkStep(scene, kStartLeavingWiiShelf);
    }
}
