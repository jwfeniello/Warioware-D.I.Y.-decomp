/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LeaveCenter ov005_021e3e84_usa_m2c_objects_sweep_sp2p4_both
#define gCenterStepFinishLeavingCenter target_022061b8
#define gSound target_020ca010
#define ResetMenuSoundState target_02005f8c
#define CancelShelfLoad target_0204020c
#define gNoCallback target_020bfc00
#define HighlightControl target_02201a5c
#define StartCenterFadeOut target_0220276c
#define SetCenterStep target_021fc004
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback gCenterStepFinishLeavingCenter;
#define kFinishLeavingCenter gCenterStepFinishLeavingCenter  /* 021e3f34 */
extern int gSound;
void ResetMenuSoundState(void *sound, int frames);
void CancelShelfLoad(Shelf *shelf);

/* The globe button of the first menu (CENTER_BUTTON_LEAVE): leaves the
 * Center. Both screens and the music fade out, no step runs any more. */
void LeaveCenter(CenterScene *scene, int button) {
    CancelShelfLoad(&scene->shelf);
    if (button != 0) {
        HighlightControl(scene, (void *)button, 1, 1);
    }
    StartCenterFadeOut(scene, kFinishLeavingCenter, 0, 1, 1);
    SetCenterStep(scene, 0, gNoCallback);
    scene->requestStep = gNoCallback;
    scene->base.control.flags |= SCENE_CONTROL_LOCKED;
    ResetMenuSoundState(&gSound, 0x10);
}
