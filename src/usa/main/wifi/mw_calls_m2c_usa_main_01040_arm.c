/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateErrorReported main_02023a14_usa_m2c
#define MarkLevelCommit main_020234d8_usa_m2c
#define LogOut main_02024468_usa_m2c
#define GetReportedErrorState main_0202364c_usa_m2c
#define SetTransferErrorState main_020239a8_usa_m2c
#define GetReportedErrorCode main_02023664_usa_m2c
#define QueueInternetLevel main_02022e68_usa_m2c
#define QueueOfflineLevel main_02022ec4_usa_m2c
#define SetLocalTransferError main_020239dc_usa_m2c
#define TransferAssertFailed target_02020b8c
#define IsTransferIdleState target_02022f04
#define QueueStateTransition target_02023130
/* NAMES END */
#include "wwdiy/transfer_calls.h"

#define CheckLastDwcError target_02215a14   /* probably DWC_GetLastError */
#define ShutDownFriendsMatch target_022171ec /* probably DWC_ShutdownFriendsMatch */

/* Reports the worker's error to the game once it is time: most at once, but
 * an error that costs the connection only when the worker is offline. */
void UpdateErrorReported(TransferWorker *worker)
{
    int report;

    if (worker->errorState == TRANSFER_ERROR_NONE) {
        return;
    }
    if (worker->errorReported != 0) {
        return;
    }
    report = 0;
    switch ((unsigned)worker->errorType) {
    default:
        break;
    case TRANSFER_DWC_ETYPE_SHOW_ERROR:
        report = 1;
        break;
    case TRANSFER_DWC_ETYPE_SHUTDOWN_GHTTP:
        report = 1;
        break;
    case TRANSFER_DWC_ETYPE_SHUTDOWN_ND:
        report = 1;
        break;
    case TRANSFER_DWC_ETYPE_SHUTDOWN_FM:
    case TRANSFER_DWC_ETYPE_DISCONNECT:
        if (worker->levelStepWaiting == 0 && worker->levelQueue[0] == TRANSFER_LEVEL_NONE
            && worker->level == TRANSFER_LEVEL_OFFLINE) {
            report = 1;
        } else {
            report = 0;
        }
        break;
    case TRANSFER_DWC_ETYPE_FATAL:
        report = 1;
        break;
    }
    if (report != 0) {
        worker->errorReported = 1;
    }
}

/* Marks the move to the next level as done, to be carried out by
 * CommitQueuedStateTransitions, or as failed, which empties the queue. A
 * `level` other than TRANSFER_LEVEL_NONE must be the one being moved to. */
void MarkLevelCommit(TransferWorker *worker, int failed, int level)
{
    if (worker->levelStep.word[0] != 0) {
        TransferAssertFailed(0xEE4);
    }
    if (level != TRANSFER_LEVEL_NONE && level != worker->levelQueue[0]) {
        return;
    }
    worker->levelCommit = 1;
    if (failed != 0) {
        worker->levelCommitClears = 1;
    }
}

/* The move from the login back to the internet level: ends the
 * friends-match part of DWC. It takes no time, so there is no step. */
void LogOut(TransferWorker *worker)
{
    ShutDownFriendsMatch();
    worker->loggedIn = 0;
    worker->friendsMatchRunning = 0;
    worker->serversUpdated = 0;
}

/* The error state for the game: 0 until the error is reported. */
int GetReportedErrorState(TransferWorker *worker)
{
    int state;

    if (worker->errorReported != 0) {
        state = worker->errorState;
        if (state != TRANSFER_ERROR_NONE) {
            return state;
        }
    }
    return TRANSFER_ERROR_NONE;
}

/* Puts the worker into an error state; there must be no error yet. */
void SetTransferErrorState(TransferWorker *worker, int state)
{
    if (worker->errorState != TRANSFER_ERROR_NONE) {
        TransferAssertFailed(0x1110);
    }
    if (worker->errorState == TRANSFER_ERROR_NONE) {
        worker->errorState = state;
    }
}

/* The error number the player sees, positive; 0 until it is reported. */
int GetReportedErrorCode(TransferWorker *worker)
{
    if (worker->errorReported != 0 && worker->errorState != TRANSFER_ERROR_NONE) {
        return 0 - worker->errorCode;
    }
    return 0;
}

/* Queues the move to the internet level; the worker must be offline. */
void QueueInternetLevel(TransferWorker *worker)
{
    if (worker->initialized == 0) {
        TransferAssertFailed(0xC61);
    }
    if (IsTransferIdleState(worker) == 0) {
        TransferAssertFailed(0xC63);
    }
    if (IsTransferIdleState(worker) == 0) {
        return;
    }
    QueueStateTransition(worker, TRANSFER_LEVEL_INTERNET);
}

/* Queues the way back offline, unless the worker is offline already. */
void QueueOfflineLevel(TransferWorker *worker)
{
    if (worker->initialized == 0) {
        TransferAssertFailed(0xC6D);
    }
    if (IsTransferIdleState(worker) != 0) {
        return;
    }
    QueueStateTransition(worker, TRANSFER_LEVEL_OFFLINE);
}

/* Records an error of the worker's own, TRANSFER_ERROR_LOCAL_DISCONNECT or
 * _FATAL, unless DWC already has one. The callers also pass their source
 * line, which is not used. */
void SetLocalTransferError(TransferWorker *worker, int error)
{
    if (error != TRANSFER_ERROR_LOCAL_DISCONNECT && error != TRANSFER_ERROR_LOCAL_FATAL) {
        TransferAssertFailed(0x1122);
    }
    if (CheckLastDwcError(0) == 0) {
        worker->localError = error;
    }
}
