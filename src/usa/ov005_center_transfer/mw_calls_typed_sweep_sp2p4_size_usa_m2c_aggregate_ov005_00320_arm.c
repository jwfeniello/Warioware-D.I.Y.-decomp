/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RequestCrateDownload ov005_021ee8b0_usa_m2c_sweep_sp2p4_aggregate_s
#define GetTransferContext_020263b8 target_020263b8
#define Transfer_SetPendingCommand10 target_02026884
#define Transfer_RequestOperationCEnabled target_020267d0
#define GetOpenCrateSlot target_021ed528
/* NAMES END */
#include "wwdiy/center.h"
void Transfer_SetPendingCommand10();
extern SceneCallback gCenterSteps2[];
extern int gCenterCrateKind;
extern int gCenterCrateSlot;
int GetTransferContext_020263b8();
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

    if (Transfer_RequestOperationCEnabled(GetTransferContext_020263b8(), 1) == 0) {
        unavailable = 1;
    } else {
        unavailable = 0;
    }
    if (unavailable == 0) {
        worker = GetTransferContext_020263b8();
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
