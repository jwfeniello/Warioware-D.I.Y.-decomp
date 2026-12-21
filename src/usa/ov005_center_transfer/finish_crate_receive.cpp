#include "wwdiy/center.h"
extern "C" {
extern int gCenterCrateKind;
extern SceneCallback gNoCallback, gCenterSteps[], gCenterSteps2[];
extern SceneCallback gCenterStepLeaveCrateOffline;
extern u8 gMessageBank[];
int GetMessageString(void *, int);
int StopStepAndLock(CenterScene *);
void ShowWindowText(CenterScene *, int text, void *window, void *frame);
int ShowPendingWifiError(CenterScene *, SceneCallback offline, SceneCallback retry);
void StampReceivedCreation(CenterScene *, int kind);
void ShowPromptChoice2(CenterScene *, void *window, SceneCallback onFirst, SceneCallback onSecond,
                       SceneCallback, SceneCallback, SceneCallback);
}

/* The product is received: stamps its header with the day and one more copy
 * and asks "Try this out?" (0x070092). */
extern "C" void FinishCrateReceive(CenterScene *scene) {
    if (StopStepAndLock(scene) != 0)
        return;
    if (ShowPendingWifiError(scene, gCenterStepLeaveCrateOffline,
                            gCenterSteps2[CENTER_STEP_RESUME_CRATE_PAGE_B - 512]) != 0)
        return;
    StampReceivedCreation(scene, gCenterCrateKind);
    ShowWindowText(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x92)),
                           &scene->control28610, &scene->baseWindow1);
    SceneCallback yes, no;
    no = gCenterSteps[CENTER_STEP_PRESS_SKIP_CRATE_TRY];
    no.adjust -= SCENE_CALLBACK_ADJUST;
    yes = gCenterSteps[CENTER_STEP_PRESS_TRY_CRATE_ITEM];
    yes.adjust -= SCENE_CALLBACK_ADJUST;
    ShowPromptChoice2(scene, &scene->control28610, yes, no, gNoCallback, gNoCallback, gNoCallback);
}
