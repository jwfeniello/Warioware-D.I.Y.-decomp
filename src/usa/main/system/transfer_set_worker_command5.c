#include "wwdiy/transfer_worker.h"

extern unsigned int *QueueMyRecords();

/* Game-side wrapper of the Wi-Fi Connection worker: queues command 5 with its
 * arguments (QueueMyRecords) on the worker the holder keeps
 * (TransferWorker.reqCommandArgs). */
void Transfer_SetWorkerCommand5(TransferWorker **holder, int commandArg0, int commandArg1, int commandArg2, int commandArg3,
                         int commandArg4)
{
  QueueMyRecords(*holder, commandArg0, commandArg1, commandArg2, commandArg3, commandArg4);
  return;
}
