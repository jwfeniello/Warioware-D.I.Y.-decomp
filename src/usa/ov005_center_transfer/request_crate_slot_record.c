#include "wwdiy/center.h"
void Transfer_SetWorkerCommand5();
extern const char *gCenterCrateSlotFields[]; /* "m_type", "m_index", "recordid" */
extern const char gCenterCrateTable[];  /* "box_us_eu" */
extern SceneCallback gCenterSteps2[];
extern int gCenterCrateKind;
extern int gCenterCrateSlot;
int GetTransferHolder();
int Transfer_RequestOperationCEnabled();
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
