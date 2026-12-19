/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishCrateCheck ov005_021ec0f0_usa_CompleteTransferModeSelection
#define gNoCallback target_020bfc00
#define SetCenterStep target_021fc004
#define StopStepAndLock target_021fc6c4
#define ShowPendingWifiError target_02200620
#define StartCenterFadeOut target_0220276c
#define MI_CpuCopy8 target_020956d8
#define DoNothing_02027bb4 target_02027bb4
#define SlideToPage target_021fbd50
/* NAMES END */
#include "wwdiy/center.h"
extern "C" {
extern SceneCallback gNoCallback, gCenterSteps[];
extern SceneCallback gCenterStepLeaveCrateOwnerOffline;
extern SceneCallback gCenterStepOpenCratePage_2, gCenterStepShowCrateFriendPage_2;
extern CenterWork *gCenterWork;
extern int gCenterCrateOwner;
extern u8 *gCenterCrateHeaders;
int StopStepAndLock(CenterScene *),
    ShowPendingWifiError(CenterScene *, SceneCallback offline, SceneCallback retry);
void StartCenterFadeOut(CenterScene *, SceneCallback done, int fast, int top, int bottom),
    SetCenterStep(CenterScene *, int, SceneCallback);
void MI_CpuCopy8(void *, void *, int), DoNothing_02027bb4(),
    SlideToPage(CenterScene *, int button, SceneCallback page, int first);
}

/* The crates were looked up: opens the player's own crates with a fade, or
 * shows the list of friends. Errors show their own window first. */
extern "C" void FinishCrateCheck(CenterScene *scene) {
    if (StopStepAndLock(scene) ||
        ShowPendingWifiError(scene, gCenterStepLeaveCrateOwnerOffline, gCenterSteps[CENTER_STEP_RESUME_CRATE_OWNER_PAGE]))
        return;
    if (gCenterCrateOwner == CENTER_CRATE_OWN)
        gCenterWork->ownCrateChecked = 1;
    if (gCenterCrateOwner == CENTER_CRATE_FRIEND)
        gCenterWork->friendCratesChecked = 1;
    SetCenterStep(scene, 0, gNoCallback);
    scene->root.flags &= ~SCENE_CONTROL_LOCKED;
    if (!gCenterCrateOwner) {
        MI_CpuCopy8(gCenterWork->ownHeaders, gCenterCrateHeaders, CENTER_CRATE_HEADERS_SIZE);
        StartCenterFadeOut(scene, gCenterStepOpenCratePage_2, 1, 0, 1);
        SetCenterStep(scene, 0, gNoCallback);
    } else {
        DoNothing_02027bb4();
        SlideToPage(scene, 0, gCenterStepShowCrateFriendPage_2, 1);
    }
}
