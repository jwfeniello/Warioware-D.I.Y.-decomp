#include "wwdiy/center.h"
void Transfer_SetPendingCommand10();
extern SceneCallback gCenterSteps2[];
extern int gCenterCrateKind;
extern int gCenterCrateSlot;
int GetTransferHolder();
int Transfer_RequestOperationCEnabled();
CenterCrateSlot * GetOpenCrateSlot();

/* Request step: downloads the selected slot's file to transferBuffer (at
 * most its size). */
void RequestCrateDownload(CenterScene *scene) {
    unsigned int fileSize;
    unsigned int bufferSize;
    int worker;
    int unavailable;
    unsigned int *size;
    unsigned int recordSize;
    CenterCrateSlot *record;

    if (Transfer_RequestOperationCEnabled(GetTransferHolder(), 1) == 0) {
        unavailable = 1;
    } else {
        unavailable = 0;
    }
    if (unavailable == 0) {
        worker = GetTransferHolder();
        record = GetOpenCrateSlot(scene, gCenterCrateKind, gCenterCrateSlot);
        bufferSize = sizeof(scene->transferBuffer);
        recordSize = (unsigned int)record->fileSize;
        fileSize = recordSize;
        if (recordSize > sizeof(scene->transferBuffer)) {
            size = &bufferSize;
        } else {
            size = &fileSize;
        }
        Transfer_SetPendingCommand10(worker, record->fileId, scene->transferBuffer, *size);
        scene->requestStep = gCenterSteps2[CENTER_STEP_UNPACK_CRATE_ITEM - 512];
    }
}
