#include "wwdiy/center.h"
extern const char *gCenterFileTimeField[]; /* "m_file_id.create_time" */
extern const char gCenterCrateTable[];  /* "box_us_eu" */
extern SceneCallback gCenterSteps2[];
extern int GetTransferHolder();
extern int Transfer_SetCommandParams();
extern int gCenterCrateKind;
extern int gCenterCrateSlot;
extern int GetOpenCrateSlot();
extern int ReadCrateItemTime();

/* Last request step of shipping: asks for the time the server gave the new
 * file (ReadCrateItemTime), for the date on the slot's balloon. */
void RequestCrateItemTime(CenterScene *scene) {
    int *worker;
    CenterCrateSlot *record;

    worker = GetTransferHolder();
    record = GetOpenCrateSlot((int) scene, gCenterCrateKind, gCenterCrateSlot);
    record->exists = 1;
    Transfer_SetCommandParams((int) worker, (int) gCenterCrateTable, (int) &record->recordId, 1, gCenterFileTimeField, 1, ReadCrateItemTime, scene);
    { typedef struct { unsigned int x; unsigned int y; } Pair; *(Pair *)&scene->requestStep = *(const Pair *)&gCenterSteps2[CENTER_STEP_FINISH_CRATE_SHIP_REQUESTS - 512]; }
}
