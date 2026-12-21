#include "wwdiy/transfer_worker.h"

extern unsigned int *QueueGetRecords();

/* Game-side wrapper of the Wi-Fi Connection worker: queues a command with
 * seven arguments (QueueGetRecords) on the worker the holder keeps
 * (TransferWorker.reqCommandArgs). */
void Transfer_SetCommandParams(TransferWorker **holder, int commandArg0, int commandArg1, int commandArg2,
                              int commandArg3, int commandArg4, int commandArg5, int commandArg6)
{
  QueueGetRecords(*holder, commandArg0, commandArg1, commandArg2, commandArg3, commandArg4, commandArg5, commandArg6);
  return;
}
