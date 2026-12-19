/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishStorageStart main_02025d84_usa_call
/* NAMES END */
#include "wwdiy/transfer_calls.h"

/* The end of every storage request routine: whether the request, whose
 * start returned `error`, is under way. If not, there is no storage call
 * and the failure is kept for the game. */
int FinishStorageStart(TransferWorker *worker, int error)
{
  if (error == 0)
    return 1;
  worker->storageCall = TRANSFER_STORAGE_IDLE;
  worker->storageFailed = 1;
  return 0;
}
