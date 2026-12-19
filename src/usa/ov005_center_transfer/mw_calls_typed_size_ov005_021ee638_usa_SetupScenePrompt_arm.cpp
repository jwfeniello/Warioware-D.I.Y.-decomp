/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishCrateDelete ov005_021ee638_usa_SetupScenePrompt
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define GetOpenCrateSlot target_021ed528
#define StopStepAndLock target_021fc6c4
#define ShowWindowText target_021fcb2c
#define ShowPendingWifiError target_02200620
#define ShowPromptSingleA target_02038514
/* NAMES END */
#include "wwdiy/center.h"
extern "C" {
extern int gCenterCrateKind;
extern int gCenterCrateSlot;
extern SceneCallback gNoCallback, gCenterSteps[];
extern SceneCallback gCenterStepLeaveCrateOffline_2;
extern u8 gMessageBank[];
int GetMessageString(void *, int);
CenterCrateSlot *GetOpenCrateSlot(CenterScene *, int, int);
int StopStepAndLock(CenterScene *);
void ShowWindowText(CenterScene *, int text, void *window, void *frame);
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
