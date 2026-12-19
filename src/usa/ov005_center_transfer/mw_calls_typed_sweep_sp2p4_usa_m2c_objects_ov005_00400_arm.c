/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowWfcMenuAfterStore ov005_021f17b0_usa_m2c_objects_sweep_sp2p4_args
#define SetPage target_021fbcd8
#define HideFooterButtons target_0220193c
#define StartCenterFadeIn target_02202800
#define gNoCallback target_020bfc00
/* NAMES END */
#include "wwdiy/center.h"
void SetPage();
void HideFooterButtons();
void StartCenterFadeIn();
extern SceneCallback gNoCallback;
extern SceneCallback gCenterStepShowWfcMenu_4;

/* Behind the dark screen: from the store back to the Nintendo WFC menu. */
void ShowWfcMenuAfterStore(CenterScene *scene) {
    StartCenterFadeIn(scene, gNoCallback);
    HideFooterButtons(scene);
    SetPage(scene, gCenterStepShowWfcMenu_4, 0);
}
