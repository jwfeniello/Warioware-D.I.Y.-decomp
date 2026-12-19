/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartLoginStep main_02024048_usa_ResetStateIndexTable
#define TransferAssertFailed target_02020b8c
#define gLoginStep target_020c0b28
#define SetLevelStep target_020230f0
/* NAMES END */
#include "wwdiy/transfer_worker.h"

extern "C" {
/* 0x020c0b28: the callback record holding UpdateConnectionStages. */
extern TransferCallback gLoginStep;
void TransferAssertFailed(int);
void SetLevelStep(TransferWorker *, TransferCallback);
}

/* Start routine of the level move 1 -> 2 (logging in): asserts that
 * neither the login nor the server update call is in flight, clears their
 * results, resets friendOrder to 0..n-1 and installs UpdateConnectionStages
 * as the level step. Returns 1 (wait for the step). The numbers passed to
 * TransferAssertFailed are source lines of failed assertions. */
extern "C" int StartLoginStep(TransferWorker *worker) {
  if (worker->slots[0].started)
    TransferAssertFailed(5197);
  worker->slots[0].answered = 0;
  worker->slots[0].value = 0;
  if (worker->slots[1].started)
    TransferAssertFailed(5201);
  worker->slots[1].answered = 0;
  worker->slots[1].value = 0;
  for (unsigned i = 0; i < worker->friendCount; ++i)
    worker->friendOrder[i] = i;
  SetLevelStep(worker, gLoginStep);
  return 1;
}
