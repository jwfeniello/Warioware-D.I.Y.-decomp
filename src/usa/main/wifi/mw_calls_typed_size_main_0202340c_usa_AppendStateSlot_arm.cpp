/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AppendQueuedLevel main_0202340c_usa_AppendStateSlot
#define SetLocalTransferError target_020239dc
/* NAMES END */
#include "wwdiy/transfer_worker.h"
extern "C" void SetLocalTransferError(TransferWorker *, int, int);

/* Appends `level` to the level queue and moves the end marker behind it.
 * A full queue raises local error 5 (fatal), passing the line number. */
extern "C" void AppendQueuedLevel(TransferWorker *worker, int level) {
  for (int i = 0; i < TRANSFER_LEVEL_QUEUE_SIZE; ++i) {
    if (worker->levelQueue[i] == TRANSFER_LEVEL_NONE) {
      worker->levelQueue[i] = level;
      if (i + 1 < TRANSFER_LEVEL_QUEUE_SIZE)
        worker->levelQueue[i + 1] = TRANSFER_LEVEL_NONE;
      return;
    }
  }
  SetLocalTransferError(worker, TRANSFER_ERROR_LOCAL_FATAL, 3750);
}
