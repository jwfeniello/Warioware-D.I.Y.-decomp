/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RequestCrateItemTime ov005_021ef388_usa_pair_copy
#define ReadCrateItemTime target_021ef72c
#define gCenterFileTimeField target_02203928
#define gCenterCrateTable target_02203b5c
#define GetTransferContext_020263b8 target_020263b8
#define Transfer_SetCommandParams target_02026894
#define GetOpenCrateSlot target_021ed528
/* NAMES END */
#include "wwdiy/center.h"
extern const char *gCenterFileTimeField[]; /* "m_file_id.create_time" */
extern const char gCenterCrateTable[];  /* "box_us_eu" */
extern SceneCallback gCenterSteps2[];
extern int GetTransferContext_020263b8();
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

    worker = GetTransferContext_020263b8();
    record = GetOpenCrateSlot((int) scene, gCenterCrateKind, gCenterCrateSlot);
    record->exists = 1;
    Transfer_SetCommandParams((int) worker, (int) gCenterCrateTable, (int) &record->recordId, 1, gCenterFileTimeField, 1, ReadCrateItemTime, scene);
    { typedef struct { unsigned int x; unsigned int y; } Pair; *(Pair *)&scene->requestStep = *(const Pair *)&gCenterSteps2[CENTER_STEP_FINISH_CRATE_SHIP_REQUESTS - 512]; }
}
