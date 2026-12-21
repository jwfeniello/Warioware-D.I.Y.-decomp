typedef int s32;
#include "wwdiy/transfer_worker.h"

s32 GetLastConnectionState(TransferWorker *);

/* Whether the worker is offline with no step running and nothing queued. */
s32 IsTransferIdleState(TransferWorker *worker)
{
  if ((worker->levelStepWaiting == 0) && (worker->levelQueue[0] == TRANSFER_LEVEL_NONE))
  {
    if (GetLastConnectionState(worker) == TRANSFER_LEVEL_OFFLINE)
    {
      return 1;
    }
  }
  return 0;
}
