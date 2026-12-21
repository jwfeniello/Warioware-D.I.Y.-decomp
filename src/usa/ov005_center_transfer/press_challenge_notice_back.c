#include "wwdiy/center.h"
extern SceneCallback gNoCallback;
extern SceneCallback gCenterSteps[];
extern SceneCallback gCenterStepReturnToChallengeFromNotice;
void StartMotionDelay(void *, unsigned short frames);
void SetFooterButton(CenterScene *, int, int, int);
void ShowTopNotice(CenterScene *, int show, int);

/* "Back" on the challenge's notice: turns back to the first page after 8
 * frames (ShowPreviousChallengeNotice), or leaves the notice. */
void PressChallengeNoticeBack(CenterScene *scene) {
    extern void SetCenterStep(CenterScene *, int, SceneCallback);
    extern void StartCenterFadeOut();
    int bottomScreen;
    int topScreen;
    void *receiver;

    if (scene->noticePage > 0) {
        SetFooterButton(scene, CENTER_BUTTON_STORE_STAMP_OK, 0, 0);
        receiver = scene;
        if (scene != 0) {
            receiver = &scene->base.control;
        }
        scene->root.receiver = receiver;
        StartMotionDelay(&scene->root, 8U);
        {
            struct Point { int x, y; } point;
            point.x = gCenterSteps[CENTER_STEP_SHOW_PREVIOUS_CHALLENGE_NOTICE].function;
            point.y = gCenterSteps[CENTER_STEP_SHOW_PREVIOUS_CHALLENGE_NOTICE].adjust - SCENE_CALLBACK_ADJUST;
            *(struct Point *)&scene->root.done = point;
        }
        scene->root.flags = (unsigned char)(scene->root.flags | SCENE_CONTROL_LOCKED);
        return;
    }
    topScreen = 0;
    bottomScreen = 1;
    StartCenterFadeOut(scene, gCenterStepReturnToChallengeFromNotice, 1U, topScreen, bottomScreen);
    SetCenterStep(scene, 0, gNoCallback);
    ShowTopNotice(scene, 0, 0);
}
