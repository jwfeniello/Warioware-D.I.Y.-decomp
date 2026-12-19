/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PushTransferEvent main_02023d6c_usa_typed_bounded
#define SetLocalTransferError target_020239dc
/* NAMES END */
#include "wwdiy/transfer_calls.h"

/* Queues an event of the connection dialogue for the game: its kind (enum
 * TransferEvent) and value. A full queue is a fatal error of the worker. */
void PushTransferEvent(TransferWorker *worker, int kind, int value)
{
  int i;

  for (i = 0; i < TRANSFER_EVENT_SLOTS; ++i) {
    if (worker->eventKind[i] == TRANSFER_EVENT_NONE) {
      worker->eventKind[i] = kind;
      worker->eventValue[i] = value;
      return;
    }
  }
  SetLocalTransferError(worker, TRANSFER_ERROR_LOCAL_FATAL, 4815);
}
