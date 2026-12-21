#include "wwdiy/center.h"
void Transfer_QueueWorkerCommand2();
extern const char gCenterFieldEnable[]; /* "m_enable" */
extern const char gCenterCrateTable[]; /* "box_us_eu" */
extern const char gCenterFieldFileId[]; /* "m_file_id" */
extern SceneCallback gCenterSteps2[];
extern int gCenterCrateKind;
extern int gCenterCrateSlot;
extern CenterWork *gCenterWork;
int GetTransferHolder();
int Transfer_RequestOperationCEnabled();
CenterCrateSlot * GetOpenCrateSlot();

/* Request step: empties the selected slot's record on the server (m_enable
 * 0, no file). */
void RequestCrateDelete(CenterScene *scene) {
    int worker;
    int unavailable;
    CenterCrateSlot *record;

    if (Transfer_RequestOperationCEnabled(GetTransferHolder(), 1) == 0) {
        unavailable = 1;
    } else {
        unavailable = 0;
    }
    if (unavailable != 0) {
        return;
    }
    scene->requestStep = gCenterSteps2[CENTER_STEP_FINISH_CRATE_DELETE_REQUESTS - 512];
    worker = GetTransferHolder();
    record = GetOpenCrateSlot(scene, gCenterCrateKind, gCenterCrateSlot);
    gCenterWork->fields[0].name = gCenterFieldEnable;
    gCenterWork->fields[0].type = CENTER_FIELD_BOOLEAN;
    gCenterWork->fields[0].number = 0;
    gCenterWork->fields[1].name = gCenterFieldFileId;
    gCenterWork->fields[1].type = CENTER_FIELD_INT;
    gCenterWork->fields[1].number = 0;
    Transfer_QueueWorkerCommand2(worker, gCenterCrateTable, record->recordId, gCenterWork->fields, 2);
}
