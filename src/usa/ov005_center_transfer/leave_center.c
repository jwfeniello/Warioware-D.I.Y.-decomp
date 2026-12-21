#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback gCenterStepFinishLeavingCenter;
#define kFinishLeavingCenter gCenterStepFinishLeavingCenter  /* 021e3f34 */
extern int gSound;
void StopMusic(void *sound, int frames);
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
    StopMusic(&gSound, 0x10);
}
