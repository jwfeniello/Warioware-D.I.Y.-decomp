/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressChallengeNoticeNext ov005_021f1d2c_usa_point_update
#define gNoCallback target_020bfc00
#define StartMotionDelay target_0200f274
#define SetFooterButton target_0220185c
#define ShowTopNotice target_0220356c
#define SetCenterStep target_021fc004_a2268080218
#define StartCenterFadeOut target_0220276c_a1051944562
/* NAMES END */
#include "wwdiy/center.h"
extern SceneCallback gNoCallback;
extern SceneCallback gCenterSteps[];
extern SceneCallback gCenterStepOpenChallengeShelf;
void StartMotionDelay(void *, unsigned short frames);
void SetFooterButton(CenterScene *, int, int, int);
void ShowTopNotice(CenterScene *, int show, int);

/* "Next" or "OK" on the challenge's notice: turns to the second page after
 * 8 frames (ShowNextChallengeNotice), or goes on to the shelf. */
void PressChallengeNoticeNext(CenterScene *scene) {
    extern void SetCenterStep(CenterScene *, int, SceneCallback);
    extern void StartCenterFadeOut();
    int bottomScreen;
    int topScreen;
    void *receiver;

    if (scene->noticePage < 1) {
        SetFooterButton(scene, CENTER_BUTTON_STORE_BACK, 0, 0);
        receiver = scene;
        if (scene != 0) {
            receiver = &scene->base.control;
        }
        scene->root.receiver = receiver;
        StartMotionDelay(&scene->root, 8U);
        {
            struct Point { int x, y; } point;
            point.x = gCenterSteps[CENTER_STEP_SHOW_NEXT_CHALLENGE_NOTICE].function;
            point.y = gCenterSteps[CENTER_STEP_SHOW_NEXT_CHALLENGE_NOTICE].adjust - SCENE_CALLBACK_ADJUST;
            *(struct Point *)&scene->root.done = point;
        }
        scene->root.flags = (unsigned char)(scene->root.flags | SCENE_CONTROL_LOCKED);
        return;
    }
    topScreen = 0;
    bottomScreen = 1;
    StartCenterFadeOut(scene, gCenterStepOpenChallengeShelf, 1U, topScreen, bottomScreen);
    SetCenterStep(scene, 0, gNoCallback);
    ShowTopNotice(scene, 0, 0);
}
