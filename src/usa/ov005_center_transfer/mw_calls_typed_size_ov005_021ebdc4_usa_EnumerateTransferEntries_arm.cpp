/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RequestCrateRecords ov005_021ebdc4_usa_EnumerateTransferEntries
#define ReadOwnCrateRecords target_021ec2e0
#define GetTransferHolder target_020263b8
#define MI_CpuFill8 target_0209561c
#define gCenterCrateTable target_02203b5c
#define gCenterCrateFields target_022039f4
#define Transfer_RequestOperationCEnabled target_020267d0
#define Transfer_IsFriendRegistered target_02026624
#define Transfer_GetFriendProfileId target_02026654
#define Transfer_SetWorkerCommand5 target_02026844
/* NAMES END */
#include "wwdiy/center.h"
#define CRATE_RECORD_FIELDS 10
extern "C" {
extern SceneCallback gCenterSteps[];
extern int gCenterCrateOwner;
extern CenterWork *gCenterWork;
extern const char gCenterCrateTable[];         /* "box_us_eu" */
extern const char *gCenterCrateFields[CRATE_RECORD_FIELDS]; /* all the fields of a crate record */
extern u8 ReadOwnCrateRecords[];
int GetTransferHolder(), Transfer_RequestOperationCEnabled(int, int),
    Transfer_IsFriendRegistered(int, unsigned), Transfer_GetFriendProfileId(int, unsigned);
void MI_CpuFill8(void *, int, int),
    Transfer_SetWorkerCommand5(int, const char *table, const char **fields, int fieldCount,
                               void *callback, CenterScene *);
}
/* Whether the storage service cannot take a request yet. */
static int unavailable() { return Transfer_RequestOperationCEnabled(GetTransferHolder(), 1) == 0; }

/* Request step of "Checking contents of the Storage Crates...", once the
 * storage service runs: asks for the player's own crate records
 * (ReadOwnCrateRecords gets them), or gathers the profile numbers of the
 * friends whose crates RequestFriendCratePage asks for, five at a time. */
extern "C" void RequestCrateRecords(CenterScene *scene) {
    if (unavailable())
        return;
    int worker = GetTransferHolder();
    if (!gCenterCrateOwner) {
        MI_CpuFill8(gCenterWork->ownSlots, 0, sizeof(gCenterWork->ownSlots));
        Transfer_SetWorkerCommand5(worker, gCenterCrateTable, gCenterCrateFields, CRATE_RECORD_FIELDS,
                                   ReadOwnCrateRecords, scene);
    } else {
        MI_CpuFill8(gCenterWork->crates.slots, 0, sizeof(gCenterWork->crates.slots));
        gCenterWork->crates.requestPage = 0;
        gCenterWork->crates.count = 0;
        for (unsigned i = 0; i < CENTER_FRIENDS; i++) {
            int id = Transfer_IsFriendRegistered(worker, i) ? Transfer_GetFriendProfileId(worker, i) : 0;
            if (id > 0) {
                gCenterWork->crates.ownerIds[gCenterWork->crates.count] = id;
                gCenterWork->crates.friends[gCenterWork->crates.count] = i;
                ++gCenterWork->crates.count;
            }
        }
        scene->requestStep = gCenterSteps[CENTER_STEP_REQUEST_FRIEND_CRATE_PAGE];
        return;
    }
    scene->requestStep = gCenterSteps[CENTER_STEP_COPY_SHELF_HEADERS_2];
}
