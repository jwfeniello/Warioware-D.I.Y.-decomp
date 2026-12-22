#include "wwdiy/center.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/ov005_center_transfer.h"
extern "C" {
extern SceneCallback gNoCallback, gCenterSteps[];
extern SceneCallback gCenterStepLeaveCrateOffline_2;
CenterCrateSlot *GetOpenCrateSlot(CenterScene *, int, int);
int StopStepAndLock(CenterScene *);
int ShowPendingWifiError(CenterScene *, SceneCallback offline, SceneCallback retry);
void ShowPromptSingleA(CenterScene *, SceneCallback, SceneCallback);
}

/* The product is deleted from the crate: "Crate is now empty." (0x070040). */
extern "C" void FinishCrateDelete(CenterScene *scene) {
    if (StopStepAndLock(scene) != 0)
        return;
    if (ShowPendingWifiError(scene, gCenterStepLeaveCrateOffline_2,
                            gCenterSteps[CENTER_STEP_RESUME_CRATE_PAGE]) != 0)
        return;
    CenterCrateSlot *record = GetOpenCrateSlot(scene, gCenterCrateKind, gCenterCrateSlot);
    record->filled = 0;
    ShowWindowText(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x40)),
                           &scene->control28610, &scene->baseWindow1);
    SceneCallback onClose;
    onClose = gCenterSteps[CENTER_STEP_REFRESH_CRATE_AFTER_DELETE];
    onClose.adjust -= SCENE_CALLBACK_ADJUST;
    ShowPromptSingleA(scene, onClose, gNoCallback);
}
