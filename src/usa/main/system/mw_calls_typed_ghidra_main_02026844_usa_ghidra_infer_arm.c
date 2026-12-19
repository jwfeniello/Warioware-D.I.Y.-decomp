/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Transfer_SetWorkerCommand5 main_02026844_usa_ghidra_infer
#define SetWorkerCommand5 target_02022434
/* NAMES END */
#include "wwdiy/transfer_worker.h"

extern unsigned int *SetWorkerCommand5();

/* Game-side wrapper of the Wi-Fi Connection worker: queues command 5 with its
 * arguments (SetWorkerCommand5) on the worker the holder keeps
 * (TransferWorker.reqCommandArgs). */
void Transfer_SetWorkerCommand5(TransferWorker **holder, int commandArg0, int commandArg1, int commandArg2, int commandArg3,
                         int commandArg4)
{
  SetWorkerCommand5(*holder, commandArg0, commandArg1, commandArg2, commandArg3, commandArg4);
  return;
}
