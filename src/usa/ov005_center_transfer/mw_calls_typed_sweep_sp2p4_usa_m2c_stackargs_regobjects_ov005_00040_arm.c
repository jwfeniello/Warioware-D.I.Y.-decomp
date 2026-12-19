/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenWirelessNotice ov005_021e4ac0_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define gCenterStepReopenWirelessNotice target_02206158
#define SetCenterStep target_021fc004_a1051944562
#define StartCenterFadeOut target_0220276c_a1051944562
#define gNoCallback target_020bfc00
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback gCenterStepReopenWirelessNotice;
extern void SetCenterStep(CenterScene *scene, int set, SceneCallback step);
extern void StartCenterFadeOut(CenterScene *scene, SceneCallback done, int slow, int top, int touch);
#define kReopenWirelessNotice gCenterStepReopenWirelessNotice  /* 021e413c */

/* The button "Wireless Communication Notice": fades to the notice. */
void OpenWirelessNotice(CenterScene *scene) {
    StartCenterFadeOut(scene, kReopenWirelessNotice, 1U, 0, 1);
    SetCenterStep(scene, 0, gNoCallback);
}
