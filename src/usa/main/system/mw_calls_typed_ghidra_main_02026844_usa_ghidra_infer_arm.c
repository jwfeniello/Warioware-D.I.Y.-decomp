/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Transfer_SetWorkerCommand5 main_02026844_usa_ghidra_infer
#define QueueMyRecords target_02022434
/* NAMES END */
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
