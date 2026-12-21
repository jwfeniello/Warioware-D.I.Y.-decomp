typedef unsigned char uchar;
#include "wwdiy/transfer_worker.h"
extern "C" {
int ShutDownTransferWorker(TransferWorker *), OS_IsThreadTerminated(void *), OS_DisableInterrupts();
void RequestWorkerUpdate(TransferWorker *), OS_Sleep(int), OS_RestoreInterrupts(int),
    OS_WakeupThreadDirect(void *), ClearTransferEvents(TransferWorker *);
/* Each frees the buffer in *slot, if any, and clears the slot. */
void FreeWorkerBufferD(TransferWorker *, TransferFriend **),
    FreeWorkerBufferC(TransferWorker *, uchar **),
    FreeWorkerBufferB(TransferWorker *, unsigned int **),
    FreeWorkerBufferA(TransferWorker *, TransferUserData **);
}
/* Interrupts are off while one of these exists. */
struct InterruptGuard {
  int saved;
  InterruptGuard() : saved(OS_DisableInterrupts()) {}
  ~InterruptGuard() { OS_RestoreInterrupts(saved); }
};

/* Shuts an initialized worker down: keeps requesting updates until
 * ShutDownTransferWorker reports it done, then (when it has a thread) asks
 * the thread to stop, waits for it to go idle and wakes it until it has
 * terminated. Frees every buffer of the worker and of the status
 * snapshot, and clears the event queue. */
extern "C" void ReleaseWorkerResources(TransferWorker *worker) {
  uchar threadIdle;
  int status;

  if (worker->initialized != '\0') {
    if (worker->manualUpdates == '\0') {
      while (status = ShutDownTransferWorker(worker), status == 0) {
        RequestWorkerUpdate(worker);
        OS_Sleep(10);
      }
    }
    if (worker->manualUpdates == '\0') {
      {
        InterruptGuard guard;
        worker->stopThread = '\x01';
      }
      while (status = OS_IsThreadTerminated(worker->thread), status == 0) {
        {
          InterruptGuard guard;
          threadIdle = worker->threadIdle;
        }
        if (threadIdle != '\0')
          break;
        OS_Sleep(1);
      }
      while (status = OS_IsThreadTerminated(worker->thread), status == 0) {
        OS_WakeupThreadDirect(worker->thread);
        OS_Sleep(1);
      }
      worker->stopThread = '\0';
    }
    FreeWorkerBufferD(worker, &worker->scratchFriend);
    FreeWorkerBufferD(worker, &worker->pendingFriend);
    FreeWorkerBufferD(worker, &worker->selfFriend);
    FreeWorkerBufferC(worker, &worker->friendData);
    FreeWorkerBufferC(worker, &worker->friendFlags);
    FreeWorkerBufferB(worker, &worker->friendOrder);
    FreeWorkerBufferD(worker, &worker->friends);
    worker->friendCount = 0;
    FreeWorkerBufferA(worker, &worker->userData);
    FreeWorkerBufferA(worker, &worker->statusUserData);
    FreeWorkerBufferC(worker, &worker->statusFriendData);
    FreeWorkerBufferC(worker, &worker->statusFriendFlags);
    FreeWorkerBufferB(worker, &worker->statusFriendOrder);
    FreeWorkerBufferD(worker, &worker->statusFriends);
    worker->initialized = '\0';
    worker->manualUpdates = '\0';
    ClearTransferEvents(worker);
  }
  return;
}
