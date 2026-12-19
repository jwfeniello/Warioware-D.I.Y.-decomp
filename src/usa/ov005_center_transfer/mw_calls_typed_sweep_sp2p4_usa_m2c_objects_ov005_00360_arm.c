/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReturnToCrateFromShelf ov005_021eef4c_usa_m2c_objects_sweep_sp2p4_args
#define ReturnToCrateFromPlacement ov005_021ef838_usa_m2c_objects_sweep_sp2p4_args
#define SetPage target_021fbcd8
#define StartCenterFadeIn target_02202800
#define LoadCatalog target_02202a90
/* NAMES END */
#include "wwdiy/center.h"
void SetPage();
void StartCenterFadeIn();
void LoadCatalog();
extern SceneCallback gCenterStepShowCratePage;
extern SceneCallback gCenterStepStartCrateDoorAnimation;
extern SceneCallback gCenterStepShowCratePage_2;
extern SceneCallback gCenterStepStartCrateDoorAnimation_2;
extern int gCenterCrateKind;

/* Behind the dark screen: from the shelf back to the open crate, whose
 * doors open after the fade. */
void ReturnToCrateFromShelf(CenterScene *scene) {
    SetPage(scene, gCenterStepShowCratePage, 0);
    StartCenterFadeIn(scene, gCenterStepStartCrateDoorAnimation_2);
}

/* The same after a received product was put on the shelf: loads the shelf's
 * headers again first. */
void ReturnToCrateFromPlacement(CenterScene *scene) {
    LoadCatalog(scene, gCenterCrateKind, 1);
    SetPage(scene, gCenterStepShowCratePage_2, 0);
    StartCenterFadeIn(scene, gCenterStepStartCrateDoorAnimation);
}
