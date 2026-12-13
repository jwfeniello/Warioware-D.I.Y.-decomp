/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RequestOperationCEnabled main_02022360_usa_ast
/* NAMES END */
typedef int s32;
typedef signed char s8;
#include "wwdiy/transfer_worker.h"

/* Asks the worker to switch operation C on (`enable` != 0) or off.
 * Returns 1 when it already is in that state (running, or ready), else
 * queues the request unless one is queued already and returns 0. */
s32 RequestOperationCEnabled(TransferWorker *worker, s8 enable)
{
  if ((enable != 0) && (worker->statusOperationCRunning != 0))
  {
    return 1;
  }
  if ((enable == 0) && (worker->statusOperationCReady != 0))
  {
    return 1;
  }
  if (worker->reqEnableOperationC == 0)
  {
    worker->reqEnableOperationC = 1;
    worker->reqOperationCEnabled = enable;
  }
  return 0;
}
