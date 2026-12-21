typedef unsigned char u8;
#include "wwdiy/transfer_worker.h"
extern "C" {
int OS_DisableInterrupts();
void OS_RestoreInterrupts(int), MpAssertFailed(int), TransferAssertFailed(int),
    ExchangeTransferRequests(TransferWorker *), OS_WakeupThreadDirect(void *);
}
/* Interrupts are off while one of these exists. */
struct InterruptGuard {
  int saved;
  InterruptGuard() : saved(OS_DisableInterrupts()) {}
  ~InterruptGuard() { OS_RestoreInterrupts(saved); }
};

/* Asks the worker thread for one more update (the game calls it once per
 * frame, probably). Stops (TransferAssertFailed does not return) if an update
 * is pending on an uninitialized worker. Does nothing for a worker that
 * the game updates itself. Counts the request; when no update is pending
 * yet, first runs ExchangeTransferRequests here to exchange requests and
 * status, then marks one pending and wakes the thread if it sleeps. */
extern "C" void RequestWorkerUpdate(TransferWorker *worker) {
  if (!worker->initialized && worker->updatePending)
    TransferAssertFailed(750);
  if (!worker->initialized || worker->manualUpdates)
    return;
  int pending, idle;
  {
    InterruptGuard guard;
    pending = worker->updatePending;
    idle = worker->threadIdle;
  }
  ++worker->updateRequests;
  if (!pending)
    ExchangeTransferRequests(worker);
  {
    InterruptGuard guard;
    worker->updatePending = 1;
  }
  if (idle)
    OS_WakeupThreadDirect(worker->thread);
}
