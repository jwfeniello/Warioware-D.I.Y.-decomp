/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RequestOperationBEnabled main_02022294_usa_ast
/* NAMES END */
typedef int s32;
typedef signed char s8;
#include "wwdiy/transfer_worker.h"

/* Asks the worker to switch operation B on (`enable` != 0) or off.
 * Returns 1 when it already is in that state (running, or ready), else
 * queues the request unless one is queued already and returns 0. */
s32 RequestOperationBEnabled(TransferWorker *worker, s8 enable)
{
  if ((enable != 0) && (worker->statusOperationBRunning != 0))
  {
    return 1;
  }
  if ((enable == 0) && (worker->statusOperationBReady != 0))
  {
    return 1;
  }
  if (worker->reqEnableOperationB == 0)
  {
    worker->reqEnableOperationB = 1;
    worker->reqOperationBEnabled = enable;
  }
  return 0;
}
