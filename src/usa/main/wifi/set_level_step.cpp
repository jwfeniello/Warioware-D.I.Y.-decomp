#include "wwdiy/transfer_worker.h"

/* TransferWorker.levelStep as a member function pointer. */
typedef int (TransferWorker::*TransferStep)();
extern "C" void TransferAssertFailed(int);

/* Installs the step routine the worker runs every update until the move
 * to the next level ends (the move start routines call it). Stops
 * (TransferAssertFailed does not return) if one is installed already. */
extern "C" void SetLevelStep(TransferWorker *worker, TransferStep step) {
  if (*(TransferStep *)&worker->levelStep)
    TransferAssertFailed(3481);
  *(TransferStep *)&worker->levelStep = step;
}
