/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunBackgroundWorker main_02026130_usa_RunBackgroundWorker
#define OS_DisableInterrupts target_02094b6c
#define OS_RestoreInterrupts target_02094b80
#define UpdateTransferWorker target_02021090
#define OS_SleepThread target_02093424
/* NAMES END */
#include "wwdiy/transfer_worker.h"

extern "C" {
unsigned OS_DisableInterrupts();
void OS_RestoreInterrupts(unsigned);
void UpdateTransferWorker(TransferWorker *);
void OS_SleepThread(int);
}
/* Interrupts off for the scope (OS_DisableInterrupts / OS_RestoreInterrupts). */
struct Guard {
  unsigned irq;
  Guard() : irq(OS_DisableInterrupts()) {}
  ~Guard() { OS_RestoreInterrupts(irq); }
};

/* The worker thread's function: loops one worker update
 * (UpdateTransferWorker) per wake-up. With interrupts off it
 * clears threadIdle and checks stopThread (then ends, marking itself idle);
 * after the update it clears updatePending, sets threadIdle and sleeps
 * until RequestWorkerUpdate wakes it. */
extern "C" void RunBackgroundWorker(TransferWorker *worker) {
  for (;;) {
    {
      Guard lock;
      worker->threadIdle = 0;
      if (worker->stopThread) {
        worker->updatePending = 0;
        worker->threadIdle = 1;
        break;
      }
    }
    UpdateTransferWorker(worker);
    {
      Guard lock;
      worker->updatePending = 0;
      worker->threadIdle = 1;
    }
    OS_SleepThread(0);
  }
}
