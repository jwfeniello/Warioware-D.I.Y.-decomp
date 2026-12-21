#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kStartStoreFiles gCenterSteps[379]  /* 021eaae8 */
#define kReadClosedFlag gCenterSteps[377]  /* 021eac70 */
#define kReadWeeklyEnd gCenterSteps[150]  /* 021eacf0 */
#define kRequestThemeFiles gCenterSteps[11]  /* 021eb210 */
int Transfer_RequestFileCount();                     /* asks how many files fit three search keys */
extern int RequestThemeCount_data_02203ae0;                /* "t" */
extern int str_w_end;                /* "w_end" */
extern int str_closed;                /* "closed" */
extern CenterWork *gCenterWork;
int GetTransferHolder();         /* the Wi-Fi worker */
int Transfer_RequestOperationBEnabled();
int Transfer_GetFileCount();                /* files that fit the last question */
int Transfer_RequestOperationCEnabled();

/* Steps of the NinSoft Store's download. */

/* The challenge entries are known: turns the storage service off. */
void StopStorageService(CenterScene *scene) {
    int refused;

    if (Transfer_RequestOperationCEnabled(GetTransferHolder(), 0) == 0) {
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

    if (Transfer_RequestOperationBEnabled(GetTransferHolder(), 1) == 0) {
        refused = 1;
    } else {
        refused = 0;
    }
    if (refused != 0) {
        return;
    }
    Transfer_RequestFileCount(GetTransferHolder(), &str_closed, target_022082b0, target_022082b0);
    scene->requestStep = kReadClosedFlag;
}

/* With it the store is closed; else asks for "w_end". */
void ReadClosedFlag(CenterScene *scene) {
    int worker;

    worker = GetTransferHolder();
    if (Transfer_GetFileCount() != 0) {
        gCenterWork->store.closed = 1;
        gCenterWork->store.weeklyEnded = 1;
    } else {
        Transfer_RequestFileCount(worker, &str_w_end, target_022082b0, target_022082b0);
    }
    scene->requestStep = kReadWeeklyEnd;
}

/* The lists are sorted: asks how many challenge texts there are, "t". */
void RequestThemeCount(CenterScene *scene) {
    Transfer_RequestFileCount(GetTransferHolder(), &RequestThemeCount_data_02203ae0, target_022082b0, target_022082b0);
    scene->requestStep = kRequestThemeFiles;
}
