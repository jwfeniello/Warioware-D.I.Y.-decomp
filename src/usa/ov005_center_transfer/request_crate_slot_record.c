#include "wwdiy/center.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_wifi.h"
#include "wwdiy/decls/ov005_center_transfer.h"
void Transfer_SetWorkerCommand5();
extern const char *gCenterCrateSlotFields[]; /* "m_type", "m_index", "recordid" */
extern SceneCallback gCenterSteps2[];
CenterCrateSlot * GetOpenCrateSlot();
void FindCrateSlotRecord();

/* First request step of shipping to a crate: asks the server for the
 * player's crate records, to see whether the slot has one already
 * (FindCrateSlotRecord). */
void RequestCrateSlotRecord(CenterScene *scene) {
    int worker;
    int unavailable;

    worker = GetTransferHolder();
    if (Transfer_RequestOperationCEnabled(GetTransferHolder(), 1) == 0) {
        unavailable = 1;
    } else {
        unavailable = 0;
    }
    if (unavailable == 0) {
        GetOpenCrateSlot(scene, gCenterCrateKind, gCenterCrateSlot);
        Transfer_SetWorkerCommand5(worker, gCenterCrateTable, gCenterCrateSlotFields, 3, FindCrateSlotRecord, scene);
        scene->requestStep = gCenterSteps2[CENTER_STEP_PACK_CRATE_ITEM - 512];
    }
}
