/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenBioPage ov005_021f688c_usa_HandleTransferPromptFallback
#define gNoCallback target_020bfc00
#define StopStepAndLock target_021fc6c4
#define ShowPendingWifiError target_02200620
#define StartCenterFadeOut target_0220276c
#define SetCenterStep target_021fc004
/* NAMES END */
#include "wwdiy/center.h"
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern Callback gCenterSteps[], gCenterStepLeaveStoreShelfOffline_3, gCenterStepEnterBioPage, gNoCallback;
int StopStepAndLock(CenterScene *), ShowPendingWifiError(CenterScene *, Callback offline, Callback retry);
void StartCenterFadeOut(CenterScene *, Callback done, int fast, int top, int bottom),
    SetCenterStep(CenterScene *, int, Callback);
}

/* The bio is downloaded: opens its page with a fade. */
extern "C" void OpenBioPage(CenterScene *scene) {
    if (!StopStepAndLock(scene) &&
        !ShowPendingWifiError(scene, gCenterStepLeaveStoreShelfOffline_3,
                             gCenterSteps[CENTER_STEP_RESUME_STORE_SHELF_AFTER_BIO])) {
        StartCenterFadeOut(scene, gCenterStepEnterBioPage, 1, 0, 1);
        SetCenterStep(scene, 0, gNoCallback);
    }
}
