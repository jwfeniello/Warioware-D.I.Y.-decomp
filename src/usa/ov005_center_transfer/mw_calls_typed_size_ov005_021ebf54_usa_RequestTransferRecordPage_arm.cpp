/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RequestFriendCratePage ov005_021ebf54_usa_RequestTransferRecordPage
#define ReadFriendCrateRecords target_021ec540
#define GetTransferContext_020263b8 target_020263b8
#define gCenterCrateTable target_02203b5c
#define gCenterCrateFields target_022039f4
#define gCenterOwnersPerRequest target_02203924
#define Transfer_RequestOperationCEnabled target_020267d0
#define Transfer_SetConnectionCommandParams target_020268cc
/* NAMES END */
#include "wwdiy/center.h"
#define CRATE_RECORD_FIELDS 10
#define OWNERS_PER_REQUEST 5
extern "C" {
extern SceneCallback gCenterSteps[];
extern CenterWork *gCenterWork;
extern const char gCenterCrateTable[];         /* "box_us_eu" */
extern const char *gCenterCrateFields[CRATE_RECORD_FIELDS]; /* all the fields of a crate record */
extern const int gCenterOwnersPerRequest;            /* OWNERS_PER_REQUEST */
extern const char target_022082b0[];         /* "" */
extern const char target_02208458[];         /* "ownerid" */
extern u8 ReadFriendCrateRecords[];
int GetTransferContext_020263b8(), Transfer_RequestOperationCEnabled(int, int);
void Transfer_SetConnectionCommandParams(int, const char *table, const char **fields,
                                         int fieldCount, CenterSearch *, void *callback,
                                         CenterScene *);
}
/* Not called here, but the object file has it. */
static int unavailable() { return Transfer_RequestOperationCEnabled(GetTransferContext_020263b8(), 1) == 0; }

/* Request step: asks for the crate records of the next five friends
 * (ReadFriendCrateRecords gets them); after the last ones it goes on with
 * the headers of the player's shelves. */
extern "C" void RequestFriendCratePage(CenterScene *scene) {
    int worker = GetTransferContext_020263b8();
    int first = gCenterWork->crates.requestPage * OWNERS_PER_REQUEST;
    int remaining = gCenterWork->crates.count - first;
    int count = *(remaining < OWNERS_PER_REQUEST ? &remaining : &gCenterOwnersPerRequest);
    if (count > 0) {
        gCenterWork->search.filter = target_022082b0;
        gCenterWork->search.sort = target_02208458;
        gCenterWork->search.unknown8 = 0;
        gCenterWork->search.unknownC = 1;
        gCenterWork->search.unknown10 = 0;
        gCenterWork->search.unknown14 = 0;
        gCenterWork->search.ownerIds = gCenterWork->crates.ownerIds + first;
        gCenterWork->search.ownerCount = count;
        gCenterWork->search.unknown20 = 0;
        Transfer_SetConnectionCommandParams(worker, gCenterCrateTable, gCenterCrateFields,
                                            CRATE_RECORD_FIELDS, &gCenterWork->search,
                                            ReadFriendCrateRecords, scene);
        ++gCenterWork->crates.requestPage;
    } else
        scene->requestStep = gCenterSteps[CENTER_STEP_COPY_SHELF_HEADERS];
}
