/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MarkUserDataDirty main_020248b0_usa_m2c
#define PrepareUserData main_02024728_usa_m2c
#define IsWorkerFriendRegistered main_02024ba8_usa_m2c
#define DeleteFriendAt main_02024eac_usa_m2c
#define AreNdAndStorageStopped main_020250c4_usa_m2c
#define StopNdAndStorage main_02025094_usa_m2c
#define EnableNd main_02025108_usa_m2c
#define CancelNdCall main_02025184_usa_m2c
#define SetNdAttributes main_020251ac_usa_m2c
#define BeginNdCall main_02025620_usa_m2c
#define StopNd main_0202511c_usa_m2c
#define BeginNdCleanup main_020256ac_usa_m2c
#define EnableStorage main_02025838_usa_m2c
#define EndNdCleanup main_020256e0_usa_m2c
#define FailNdCall main_02025678_usa_m2c
#define StopStorage main_0202584c_usa_m2c
#define TransferAssertFailed target_02020b8c
#define GetUserDataFlags target_02024770
#define StartLocalConnectionStage target_02024800
#define RefreshOwnFriendData target_02024900
#define GetFriendRecordFlags target_020249b4
#define CanStartNdRequest target_02025148
/* NAMES END */
#include "wwdiy/transfer_calls.h"

#define ClearUserDataChanged target_022455bc   /* probably DWC_ClearDirtyFlag */
#define DeleteFriendRecord target_02218fcc     /* probably DWC_DeleteBuddyFriendData */
#define CancelDwcNdCall target_02216c60           /* probably DWC_NdCancelAsync */
#define SetDwcNdAttributes target_02216b88        /* probably DWC_NdSetAttr */

/* ---- User data and friends ---- */

/* Takes over changed user data: clears DWC's "changed" mark in it and asks
 * the game to save it. */
void MarkUserDataDirty(TransferWorker *worker)
{
    if (worker->initialized == 0) {
        TransferAssertFailed(0x176A);
    }
    if (worker->userData == 0) {
        TransferAssertFailed(0x176B);
    }
    ClearUserDataChanged(worker->userData);
    worker->userDataDirty = 1;
    worker->userDataDirtyChanged = 1;
}

/* Brings the user data up to date when the worker starts: makes new user
 * data if it is not valid, has it saved if it changed, and rebuilds the
 * player's own friend record. */
void PrepareUserData(TransferWorker *worker)
{
    int flags = GetUserDataFlags(worker);

    if (!(flags & TRANSFER_USER_VALID)) {
        StartLocalConnectionStage(worker);
    } else if (worker->userDataDirty != 0 || !(flags & TRANSFER_USER_UNCHANGED)) {
        target_020248b0(worker);             /* MarkUserDataDirty, above */
    }
    RefreshOwnFriendData(worker);
}

/* Whether a friend is registered in entry `index` of the worker's list. */
int IsWorkerFriendRegistered(TransferWorker *worker, unsigned index)
{
    if (worker->friends == 0 || index >= worker->friendCount) {
        TransferAssertFailed(0x186D);
    }
    if (GetFriendRecordFlags(&worker->friends[index]) & TRANSFER_FRIEND_USED) {
        return 1;
    }
    return 0;
}

/* Deletes friend `index` from the worker's list, to be saved. */
void DeleteFriendAt(TransferWorker *worker, unsigned index)
{
    if (worker->friends == 0 || index >= worker->friendCount) {
        TransferAssertFailed(0x1917);
    }
    DeleteFriendRecord(&worker->friends[index]);
    worker->userDataDirty = 1;
    worker->userDataDirtyChanged = 1;
}

/* ---- Operations B (the download library) and C (the storage) ---- */

/* Whether both operations are off and idle, so that the worker may log
 * out. */
int AreNdAndStorageStopped(TransferWorker *worker)
{
    if (worker->operationB.idle == 0 || worker->operationB.enabled != 0) {
        return 0;
    }
    if (worker->operationC.idle != 0 && worker->operationC.enabled == 0) {
        return 1;
    }
    return 0;
}

/* Switches both operations off. Returns whether both have stopped. */
int StopNdAndStorage(TransferWorker *worker)
{
    int stopped = 1;

    if (target_0202511c(worker) == 0) {      /* StopNd, below */
        stopped = 0;
    }
    if (target_0202584c(worker) == 0) {      /* StopStorage, below */
        stopped = 0;
    }
    return stopped;
}

/* Switches the download library on or off; not on during an error. */
void EnableNd(TransferWorker *worker, signed char enabled)
{
    if (worker->errorState != TRANSFER_ERROR_NONE && enabled != 0) {
        return;
    }
    worker->operationB.enabled = enabled;
}

/* Cancels the download library's call. Returns whether there was one and
 * the library took the request. */
int CancelNdCall(TransferWorker *worker)
{
    if (worker->ndBusy == 0) {
        return 0;
    }
    if (CancelDwcNdCall() != 0) {
        return 1;
    }
    return 0;
}

/* Sets the three attributes by which the download library selects files. A
 * failure is kept for the game. */
void SetNdAttributes(TransferWorker *worker, int attribute1, int attribute2,
                               int attribute3)
{
    if (CanStartNdRequest(worker) == 0) {
        worker->ndFailed = 1;
        return;
    }
    if (SetDwcNdAttributes(attribute1, attribute2, attribute3) == 0) {
        worker->ndFailed = 1;
    }
}

/* A call of the download library begins: its callback will end it. */
void BeginNdCall(TransferWorker *worker)
{
    if (worker->ndBusy != 0) {
        TransferAssertFailed(0x1B97);
    }
    if (worker->ndFailed != 0) {
        TransferAssertFailed(0x1B98);
    }
    worker->ndBusy = 1;
    worker->ndDone = 0;
    worker->ndCall = TRANSFER_ND_CALL_NONE;
    worker->ndResult = 0;
}

/* Switches the download library off. Returns whether it has stopped. */
int StopNd(TransferWorker *worker)
{
    worker->operationB.enabled = 0;
    if (worker->operationB.idle != 0 && worker->operationB.enabled == 0) {
        return 1;
    }
    return 0;
}

/* The cleanup of the download library begins. */
void BeginNdCleanup(TransferWorker *worker)
{
    if (worker->ndCleanupBusy != 0) {
        TransferAssertFailed(0x1BB0);
    }
    worker->ndCleanupBusy = 1;
    worker->ndCleanupDone = 0;
}

/* Switches the storage on or off; not on during an error. */
void EnableStorage(TransferWorker *worker, signed char enabled)
{
    if (worker->errorState != TRANSFER_ERROR_NONE && enabled != 0) {
        return;
    }
    worker->operationC.enabled = enabled;
}

/* The cleanup of the download library is over, or could not start. */
void EndNdCleanup(TransferWorker *worker)
{
    if (worker->ndCleanupBusy == 0) {
        TransferAssertFailed(0x1BBB);
    }
    worker->ndCleanupBusy = 0;
}

/* A call of the download library could not start: it failed. */
void FailNdCall(TransferWorker *worker)
{
    if (worker->ndBusy == 0) {
        TransferAssertFailed(0x1BA5);
    }
    worker->ndBusy = 0;
    worker->ndFailed = 1;
}

/* Switches the storage off. Returns whether it has stopped. */
int StopStorage(TransferWorker *worker)
{
    worker->operationC.enabled = 0;
    if (worker->operationC.idle != 0 && worker->operationC.enabled == 0) {
        return 1;
    }
    return 0;
}
