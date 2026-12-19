/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RequestCrateDelete ov005_021ee530_usa_m2c_sweep_sp2p4_aggregate
#define GetTransferContext_020263b8 target_020263b8
#define Transfer_QueueWorkerCommand2 target_0202682c
#define gCenterFieldEnable target_02203b44
#define gCenterCrateTable target_02203b5c
#define gCenterFieldFileId target_02203b68
#define Transfer_RequestOperationCEnabled target_020267d0
#define GetOpenCrateSlot target_021ed528
/* NAMES END */
#include "wwdiy/center.h"
void Transfer_QueueWorkerCommand2();
extern const char gCenterFieldEnable[]; /* "m_enable" */
extern const char gCenterCrateTable[]; /* "box_us_eu" */
extern const char gCenterFieldFileId[]; /* "m_file_id" */
extern SceneCallback gCenterSteps2[];
extern int gCenterCrateKind;
extern int gCenterCrateSlot;
extern CenterWork *gCenterWork;
int GetTransferContext_020263b8();
int Transfer_RequestOperationCEnabled();
CenterCrateSlot * GetOpenCrateSlot();

/* Request step: empties the selected slot's record on the server (m_enable
 * 0, no file). */
void RequestCrateDelete(CenterScene *scene) {
    int worker;
    int unavailable;
    CenterCrateSlot *record;

    if (Transfer_RequestOperationCEnabled(GetTransferContext_020263b8(), 1) == 0) {
        unavailable = 1;
    } else {
        unavailable = 0;
    }
    if (unavailable != 0) {
        return;
    }
    scene->requestStep = gCenterSteps2[CENTER_STEP_FINISH_CRATE_DELETE_REQUESTS - 512];
    worker = GetTransferContext_020263b8();
    record = GetOpenCrateSlot(scene, gCenterCrateKind, gCenterCrateSlot);
    gCenterWork->fields[0].name = gCenterFieldEnable;
    gCenterWork->fields[0].type = CENTER_FIELD_BOOLEAN;
    gCenterWork->fields[0].number = 0;
    gCenterWork->fields[1].name = gCenterFieldFileId;
    gCenterWork->fields[1].type = CENTER_FIELD_INT;
    gCenterWork->fields[1].number = 0;
    Transfer_QueueWorkerCommand2(worker, gCenterCrateTable, record->recordId, gCenterWork->fields, 2);
}
