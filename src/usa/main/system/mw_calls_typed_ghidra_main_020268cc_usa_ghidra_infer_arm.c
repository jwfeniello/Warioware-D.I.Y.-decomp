/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Transfer_SetConnectionCommandParams main_020268cc_usa_ghidra_infer
#define SetConnectionCommandParams target_020224dc
/* NAMES END */
#include "wwdiy/transfer_worker.h"

extern unsigned int *SetConnectionCommandParams();

/* Game-side wrapper of the Wi-Fi Connection worker: queues a command with six
 * arguments (SetConnectionCommandParams) on the worker the holder keeps
 * (TransferWorker.reqCommandArgs). */
void Transfer_SetConnectionCommandParams(TransferWorker **holder, int commandArg0, int commandArg1, int commandArg2,
                                int commandArg3, int commandArg4, int commandArg5)
{
  SetConnectionCommandParams(*holder, commandArg0, commandArg1, commandArg2, commandArg3, commandArg4, commandArg5);
  return;
}
