/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsTransferIdleState main_02022f04_usa_ast
#define GetLastConnectionState target_0202324c
/* NAMES END */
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
