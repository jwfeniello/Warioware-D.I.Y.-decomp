/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseWorkerResources main_0202178c_usa_ReleaseWorkerResources
#define FreeWorkerPtrIfSet_020219a8 target_020219a8
#define FreeWorkerPtrIfSet_02021984 target_02021984
#define OS_Sleep target_020936b0
#define CheckWorkerReleased target_02022cec
#define OS_IsThreadTerminated target_02093410
#define FreeWorkerPtrIfSet_02021960 target_02021960
#define FreeWorkerPtrIfSet_0202193c target_0202193c
#define DisableIrq target_02094b6c
#define RequestWorkerUpdate target_02020fe4
#define SetIrqDisableBit target_02094b80
#define WakeThreadLocked target_020934dc
#define ClearTransferEvents target_02023c3c
/* NAMES END */
typedef unsigned char uchar;
#include "wwdiy/transfer_worker.h"
extern "C" {
int CheckWorkerReleased(TransferWorker *), OS_IsThreadTerminated(void *), DisableIrq();
void RequestWorkerUpdate(TransferWorker *), OS_Sleep(int), SetIrqDisableBit(int),
    WakeThreadLocked(void *), ClearTransferEvents(TransferWorker *);
/* Each frees the buffer in *slot, if any, and clears the slot. */
void FreeWorkerPtrIfSet_020219a8(TransferWorker *, TransferFriend **),
    FreeWorkerPtrIfSet_02021984(TransferWorker *, uchar **),
    FreeWorkerPtrIfSet_02021960(TransferWorker *, unsigned int **),
    FreeWorkerPtrIfSet_0202193c(TransferWorker *, TransferUserData **);
}
/* Interrupts are off while one of these exists. */
struct InterruptGuard {
  int saved;
  InterruptGuard() : saved(DisableIrq()) {}
  ~InterruptGuard() { SetIrqDisableBit(saved); }
};

/* Shuts an initialized worker down: keeps requesting updates until
 * CheckWorkerReleased reports it done, then (when it has a thread) asks
 * the thread to stop, waits for it to go idle and wakes it until it has
 * terminated. Frees every buffer of the worker and of the status
 * snapshot, and clears the event queue. */
extern "C" void ReleaseWorkerResources(TransferWorker *worker) {
  uchar threadIdle;
  int status;

  if (worker->initialized != '\0') {
    if (worker->manualUpdates == '\0') {
      while (status = CheckWorkerReleased(worker), status == 0) {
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
        WakeThreadLocked(worker->thread);
        OS_Sleep(1);
      }
      worker->stopThread = '\0';
    }
    FreeWorkerPtrIfSet_020219a8(worker, &worker->scratchFriend);
    FreeWorkerPtrIfSet_020219a8(worker, &worker->pendingFriend);
    FreeWorkerPtrIfSet_020219a8(worker, &worker->selfFriend);
    FreeWorkerPtrIfSet_02021984(worker, &worker->friendData);
    FreeWorkerPtrIfSet_02021984(worker, &worker->friendFlags);
    FreeWorkerPtrIfSet_02021960(worker, &worker->friendOrder);
    FreeWorkerPtrIfSet_020219a8(worker, &worker->friends);
    worker->friendCount = 0;
    FreeWorkerPtrIfSet_0202193c(worker, &worker->userData);
    FreeWorkerPtrIfSet_0202193c(worker, &worker->statusUserData);
    FreeWorkerPtrIfSet_02021984(worker, &worker->statusFriendData);
    FreeWorkerPtrIfSet_02021984(worker, &worker->statusFriendFlags);
    FreeWorkerPtrIfSet_02021960(worker, &worker->statusFriendOrder);
    FreeWorkerPtrIfSet_020219a8(worker, &worker->statusFriends);
    worker->initialized = '\0';
    worker->manualUpdates = '\0';
    ClearTransferEvents(worker);
  }
  return;
}
