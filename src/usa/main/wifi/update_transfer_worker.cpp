typedef unsigned char u8;
#include "wwdiy/transfer_worker.h"
/* The step routine (TransferWorker.levelStep) as a member function pointer. */
typedef void (TransferWorker::*TransferAction)();
extern "C" {
void target_02215f40(), DWC_ProcessFriendsMatch(), CheckForTransferError(TransferWorker *),
    UpdateNdOperation(TransferWorker *), UpdateStorageOperation(TransferWorker *),
    UpdateLevelBusy(TransferWorker *), TransferAssertFailed(int),
    ClearTransferError(TransferWorker *), QueueStateTransition(TransferWorker *, int),
    RunQueuedStateTransitions(TransferWorker *);
int target_022163ac(), IsTransferIdleState(TransferWorker *), GetLastConnectionState(TransferWorker *);
}

/* One update of the worker. Runs the DWC processing that is active
 * (ov030 0x02215f40 while the internet connection is started, probably
 * DWC_ProcessInet; DWC_ProcessFriendsMatch while logged in), picks up a new
 * DWC error, and reads the link level (ov030 0x022163ac, probably
 * DWC_GetLinkLevel) while connected. Unless a fatal error stopped the
 * worker, it then runs the pending and background operations and the
 * current level step. While shutdownRequested is set: an idle worker is a fatal
 * stop (TransferAssertFailed does not return), a reported error is cleared,
 * otherwise a queue that ends above level 0 gets a move back to level 0.
 * Queued level changes run unless an error is being reported. */
extern "C" void UpdateTransferWorker(TransferWorker *worker) {
  if (worker->inetStarted)
    target_02215f40();
  if (worker->friendsMatchRunning)
    DWC_ProcessFriendsMatch();
  CheckForTransferError(worker);
  worker->linkLevel = 0;
  if (worker->inetConnected) {
    switch (target_022163ac()) {
    case 1: worker->linkLevel = 1; break;
    case 2: worker->linkLevel = 2; break;
    case 3: worker->linkLevel = 3; break;
    default: worker->linkLevel = 0;
    }
  }
  if (worker->errorState == TRANSFER_ERROR_FATAL || worker->errorState == TRANSFER_ERROR_LOCAL_FATAL)
    return;
  UpdateNdOperation(worker);
  UpdateStorageOperation(worker);
  if (*(TransferAction *)&worker->levelStep)
    (worker->*(*(TransferAction *)&worker->levelStep))();
  UpdateLevelBusy(worker);
  if (worker->shutdownRequested) {
    if (IsTransferIdleState(worker))
      TransferAssertFailed(0x3c8);
    if (worker->errorReported && worker->errorState)
      ClearTransferError(worker);
    else if (GetLastConnectionState(worker))
      QueueStateTransition(worker, TRANSFER_LEVEL_OFFLINE);
  }
  if (!worker->errorReported || !worker->errorState)
    RunQueuedStateTransitions(worker);
}
