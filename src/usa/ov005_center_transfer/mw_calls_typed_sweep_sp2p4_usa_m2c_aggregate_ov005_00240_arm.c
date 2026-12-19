/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StopStorageService ov005_021eaaa0_usa_m2c_sweep_sp2p4_aggregate
#define RequestClosedFlag ov005_021eac0c_usa_m2c_sweep_sp2p4_aggregate
#define ReadClosedFlag ov005_021eac70_usa_m2c_sweep_sp2p4_aggregate
#define RequestThemeCount ov005_021eb1cc_usa_m2c_sweep_sp2p4_aggregate
#define GetTransferContext_020263b8 target_020263b8
#define RequestWithFlag target_02026764
#define Transfer_RequestOperationBEnabled target_020266e4
#define Transfer_GetWord31E8 target_02026780
#define Transfer_RequestOperationCEnabled target_020267d0
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kStartStoreFiles gCenterSteps[379]  /* 021eaae8 */
#define kReadClosedFlag gCenterSteps[377]  /* 021eac70 */
#define kReadWeeklyEnd gCenterSteps[150]  /* 021eacf0 */
#define kRequestThemeFiles gCenterSteps[11]  /* 021eb210 */
int RequestWithFlag();                     /* asks how many files fit three search keys */
extern int target_02203ae0;                /* "t" */
extern int target_02203b10;                /* "w_end" */
extern int target_02203b18;                /* "closed" */
extern CenterWork *gCenterWork;
int GetTransferContext_020263b8();         /* the Wi-Fi worker */
int Transfer_RequestOperationBEnabled();
int Transfer_GetWord31E8();                /* files that fit the last question */
int Transfer_RequestOperationCEnabled();

/* Steps of the NinSoft Store's download. */

/* The challenge entries are known: turns the storage service off. */
void StopStorageService(CenterScene *scene) {
    int refused;

    if (Transfer_RequestOperationCEnabled(GetTransferContext_020263b8(), 0) == 0) {
        refused = 1;
    } else {
        refused = 0;
    }
    if (refused != 0) {
        return;
    }
    scene->requestStep = kStartStoreFiles;
}

/* Turns the download service on and asks whether there is a file
 * "closed". */
void RequestClosedFlag(CenterScene *scene) {
    int refused;

    if (Transfer_RequestOperationBEnabled(GetTransferContext_020263b8(), 1) == 0) {
        refused = 1;
    } else {
        refused = 0;
    }
    if (refused != 0) {
        return;
    }
    RequestWithFlag(GetTransferContext_020263b8(), &target_02203b18, target_022082b0, target_022082b0);
    scene->requestStep = kReadClosedFlag;
}

/* With it the store is closed; else asks for "w_end". */
void ReadClosedFlag(CenterScene *scene) {
    int worker;

    worker = GetTransferContext_020263b8();
    if (Transfer_GetWord31E8() != 0) {
        gCenterWork->store.closed = 1;
        gCenterWork->store.weeklyEnded = 1;
    } else {
        RequestWithFlag(worker, &target_02203b10, target_022082b0, target_022082b0);
    }
    scene->requestStep = kReadWeeklyEnd;
}

/* The lists are sorted: asks how many challenge texts there are, "t". */
void RequestThemeCount(CenterScene *scene) {
    RequestWithFlag(GetTransferContext_020263b8(), &target_02203ae0, target_022082b0, target_022082b0);
    scene->requestStep = kRequestThemeFiles;
}
