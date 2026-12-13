/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsAtTargetLevel main_02022e04_usa_IsSessionModeReady
#define TransferAssertFailed target_02020b8c
#define GetLastConnectionState target_0202324c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/transfer_worker.h"
extern "C" {
int GetLastConnectionState(TransferWorker *);
void TransferAssertFailed(int);
}

/* Whether the worker sits at the level its mode aims for (internet for
 * mode 0, logged in for mode 1) with no step running and nothing queued.
 * Stops (TransferAssertFailed does not return) on an unknown mode. */
extern "C" int IsAtTargetLevel(TransferWorker *worker) {
  int expected = TRANSFER_LEVEL_INTERNET;
  switch (worker->config.mode) {
  case TRANSFER_MODE_INTERNET:
    break;
  case TRANSFER_MODE_LOGIN:
    expected = TRANSFER_LEVEL_LOGGED_IN;
    break;
  default:
    TransferAssertFailed(0xc4e);
  }
  if (!worker->levelStepWaiting && worker->levelQueue[0] == TRANSFER_LEVEL_NONE &&
      expected == GetLastConnectionState(worker))
    return 1;
  return 0;
}
