/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RequestCrateSlotRecord ov005_021ef03c_usa_m2c_sweep_sp2p4_aggregate_s
#define GetTransferContext_020263b8 target_020263b8
#define FindCrateSlotRecord target_021ef5dc
#define Transfer_SetWorkerCommand5 target_02026844
#define gCenterCrateSlotFields target_022039b4
#define gCenterCrateTable target_02203b5c
#define Transfer_RequestOperationCEnabled target_020267d0
#define GetOpenCrateSlot target_021ed528
/* NAMES END */
#include "wwdiy/center.h"
void Transfer_SetWorkerCommand5();
extern const char *gCenterCrateSlotFields[]; /* "m_type", "m_index", "recordid" */
extern const char gCenterCrateTable[];  /* "box_us_eu" */
extern SceneCallback gCenterSteps2[];
extern int gCenterCrateKind;
extern int gCenterCrateSlot;
int GetTransferContext_020263b8();
int Transfer_RequestOperationCEnabled();
CenterCrateSlot * GetOpenCrateSlot();
void FindCrateSlotRecord();

/* First request step of shipping to a crate: asks the server for the
 * player's crate records, to see whether the slot has one already
 * (FindCrateSlotRecord). */
void RequestCrateSlotRecord(CenterScene *scene) {
    int worker;
    int unavailable;

    worker = GetTransferContext_020263b8();
    if (Transfer_RequestOperationCEnabled(GetTransferContext_020263b8(), 1) == 0) {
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
