/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PollErrorFlags main_0202359c_usa_PollStateFlags
#define ClearTransferError target_02023970
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/transfer_worker.h"
extern "C" void ClearTransferError(TransferWorker *, int);

/* Results of PollErrorFlags. */
enum {
  POLL_NONE = 0,
  POLL_NEEDS_SHUTDOWN = 1,  /* errorNeedsShutdown was set */
  POLL_ERROR_CLEARED = 2,   /* errorClearable with an error: it was cancelled */
  POLL_CLEARABLE = 3,       /* errorClearable without an error */
  POLL_DISCONNECTED = 4     /* (not polling) the error state is a disconnection */
};

/* Checks the error flags for a level step. When `polling`, reports (and
 * with `clear`, resets) a pending shutdown request, else a clearable
 * error, cancelling it if one is still set. Otherwise (with `clear`) drops
 * both flags, and for a disconnection error returns POLL_DISCONNECTED,
 * emptying the level queue when `clear`. */
extern "C" int PollErrorFlags(TransferWorker *worker, int clear, int polling) {
  int result = POLL_NONE;
  if (polling) {
    if (worker->errorNeedsShutdown) {
      if (clear)
        worker->errorNeedsShutdown = 0;
      result = POLL_NEEDS_SHUTDOWN;
    } else if (worker->errorClearable) {
      if (worker->errorState) {
        result = POLL_ERROR_CLEARED;
        ClearTransferError(worker, clear);
      } else {
        if (clear)
          worker->errorClearable = 0;
        result = POLL_CLEARABLE;
      }
    }
  } else {
    if (clear) {
      worker->errorNeedsShutdown = 0;
      worker->errorClearable = 0;
    }
    if (worker->errorState == TRANSFER_ERROR_DISCONNECT ||
        worker->errorState == TRANSFER_ERROR_LOCAL_DISCONNECT) {
      if (clear)
        for (int i = 0; i < TRANSFER_LEVEL_QUEUE_SIZE; ++i)
          worker->levelQueue[i] = TRANSFER_LEVEL_NONE;
      return POLL_DISCONNECTED;
    }
  }
  return result;
}
