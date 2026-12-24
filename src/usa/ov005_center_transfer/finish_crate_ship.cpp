#include "wwdiy/center.h"
#include "wwdiy/save_access.h"
/* SaveRecord.medalState[104], "Shipped to Storage Crate!" (0x390069) */
#define CRATE_MEDAL 104
extern "C" {
extern SceneCallback gNoCallback, gCenterSteps[], gCenterSteps2[];
int StopStepAndLock(CenterScene *),
    ShowPendingWifiError(CenterScene *, SceneCallback offline, SceneCallback retry);
extern u8 gMessageBank[];
void FinishDeliveryProgress(CenterScene *), WriteSaveAndWait(SaveManager *);
extern SceneCallback gCenterStepLeaveShelfOffline_2;
extern int gCenterCrateKind, gCenterCrateSlot;
extern u8 *gCenterCrateHeaders;
int GetMessageString(void *, int);
CenterCrateSlot *GetOpenCrateSlot(CenterScene *, int, int);
u8 *GetSendBuffer(CenterScene *, int kind, int);
void MI_CpuCopy8(u8 *, u8 *, int),
    ShowWindowText(CenterScene *, int text, void *window, void *frame),
    ShowPromptSingleA(CenterScene *, SceneCallback, SceneCallback);
}

/* The product is in the crate: fills in the slot, copies the product's
 * header to the open crate and tells "You shipped the product!" (0x07004b).
 * The first time it gives the medal "Shipped to Storage Crate!" and saves. */
extern "C" void FinishCrateShip(CenterScene *scene) {
    if (StopStepAndLock(scene) ||
        ShowPendingWifiError(scene, gCenterStepLeaveShelfOffline_2,
                             gCenterSteps2[CENTER_STEP_CLOSE_SHELF_AFTER_CRATE_ERROR - 512]))
        return;
    FinishDeliveryProgress(scene);
    CenterCrateSlot *record = GetOpenCrateSlot(scene, gCenterCrateKind, gCenterCrateSlot);
    record->filled = 1;
    record->downloads = 0;
    u8 *header = GetSendBuffer(scene, gCenterCrateKind, 0);
    /* The address is built in steps to match. */
    int row = gCenterCrateKind * (CENTER_CRATE_SLOTS * SAVE_HEADER_SIZE);
    row += (int)gCenterCrateHeaders;
    MI_CpuCopy8(header, (u8 *)row + gCenterCrateSlot * SAVE_HEADER_SIZE, SAVE_HEADER_SIZE);
    ShowWindowText(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x4B)),
                   &scene->control28610, &scene->baseWindow1);
    SceneCallback onClose = gCenterSteps[CENTER_STEP_CLOSE_SHELF_AFTER_CRATE_SHIP];
    onClose.adjust -= SCENE_CALLBACK_ADJUST;
    ShowPromptSingleA(scene, onClose, gNoCallback);
    if (!gSaveManager.HasMedal(CRATE_MEDAL)) {
        gSaveManager.SetMedal(CRATE_MEDAL, 1);
        gSaveManager.SetDirty(1);
        WriteSaveAndWait(&gSaveManager);
    }
}
