/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GoBackInNotice ov005_021e414c_usa_point_update
#define gCenterStepCloseWirelessNotice_2 target_02206198
#define SetCenterStep target_021fc004_a2268080218
#define StartCenterFadeOut target_0220276c_a1051944562
#define ShowTopNotice target_0220356c
#define SetFooterButton target_0220185c
#define StartMotionDelay target_0200f274
#define gNoCallback target_020bfc00
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback gCenterStepCloseWirelessNotice_2;
extern void SetCenterStep(CenterScene *scene, int set, SceneCallback step);
extern void StartCenterFadeOut(CenterScene *scene, SceneCallback done, int slow, int top, int touch);
#define kShowPreviousNoticePage gCenterSteps[86]  /* 021e43f4 */
#define kCloseWirelessNotice gCenterStepCloseWirelessNotice_2  /* 021e44b0 */
void ShowTopNotice(CenterScene *scene, int shown, int wireless);

/* "Back" in the notice, both the footer button and the one of the second
 * page: on the second page the first one again, after 8 frames; on the
 * first page closes the notice. */
void GoBackInNotice(CenterScene *scene) {
    SceneList *control;

    if (scene->noticePage > 0) {
        SetFooterButton(scene, CENTER_BUTTON_STAMP_OK, 0, 0);
        control = (SceneList *)scene;
        if (scene != 0) {
            control = &scene->base.control;
        }
        scene->root.receiver = control;
        StartMotionDelay(&scene->root, 8U);
        {
            SceneCallback done;
            done.words[0] = kShowPreviousNoticePage.words[0];
            done.words[1] = kShowPreviousNoticePage.words[1] - SCENE_CALLBACK_ADJUST;
            scene->root.done = done;
        }
        scene->root.flags |= SCENE_CONTROL_LOCKED;
        return;
    }
    StartCenterFadeOut(scene, kCloseWirelessNotice, 1U, 0, 1);
    SetCenterStep(scene, 0, gNoCallback);
    ShowTopNotice(scene, 0, 1);
}
