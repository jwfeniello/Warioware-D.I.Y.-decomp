/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishCrateShip ov005_021ef43c_usa_CopySelectedMenuRecord_v14
#define gNoCallback target_020bfc00
#define StopStepAndLock target_021fc6c4
#define ShowPendingWifiError target_02200620
#define gSaveRecord2000 target_021a4d24
#define gSaveManagerHigh target_021cad24
#define gSaveManager target_021a2d24
#define gMessageBank target_021a2760
#define FinishDeliveryProgress target_021e6ec4
#define WriteSaveAndWait target_0202c25c
#define GetMessageString target_0200c3cc
#define GetOpenCrateSlot target_021ed528
#define GetSendBuffer target_0220298c
#define MI_CpuCopy8 target_020956d8
#define ShowWindowText target_021fcb2c
#define ShowPromptSingleA target_02038514
/* NAMES END */
#include "wwdiy/center.h"
/* SaveRecord.medalState[104], "Shipped to Storage Crate!" (0x390069) */
#define CRATE_MEDAL 104
#define SAVE_CRATE_MEDAL (OFFSET_OF(SaveRecord, medalState) + CRATE_MEDAL - SAVE_RECORD_2000)
#define SAVE_DIRTY OFFSET_OF(SaveManagerHigh, dirty)
extern "C" {
extern CenterWork *gCenterWork;
extern SceneCallback gNoCallback, gCenterSteps[], gCenterSteps2[];
int StopStepAndLock(CenterScene *),
    ShowPendingWifiError(CenterScene *, SceneCallback offline, SceneCallback retry);
extern u8 gSaveRecord2000[], gSaveManagerHigh[], gSaveManager[], gMessageBank[];
void FinishDeliveryProgress(CenterScene *), WriteSaveAndWait(u8 *);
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
    record->downloads = 0;
    record->filled = 1;
    u8 *header = GetSendBuffer(scene, gCenterCrateKind, 0);
    MI_CpuCopy8(header, gCenterCrateKind * 512 + gCenterCrateHeaders + gCenterCrateSlot * 256, 256);
    ShowWindowText(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x4B)),
                           &scene->control28610, &scene->baseWindow1);
    SceneCallback onClose = gCenterSteps[CENTER_STEP_CLOSE_SHELF_AFTER_CRATE_SHIP];
    onClose.adjust -= SCENE_CALLBACK_ADJUST;
    ShowPromptSingleA(scene, onClose, gNoCallback);
    u8 *save = gSaveRecord2000;
    if (!save[SAVE_CRATE_MEDAL]) {
        save[SAVE_CRATE_MEDAL] = 1;
        gSaveManagerHigh[SAVE_DIRTY] = 1;
        WriteSaveAndWait(gSaveManager);
    }
}
