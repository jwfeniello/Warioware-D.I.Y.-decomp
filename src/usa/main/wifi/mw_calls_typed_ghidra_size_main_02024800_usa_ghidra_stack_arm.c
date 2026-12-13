/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartLocalConnectionStage main_02024800_usa_ghidra_stack
#define TransferAssertFailed target_02020b8c
#define StartConnectionStage target_020248b0
/* NAMES END */
#include "wwdiy/transfer_worker.h"

extern int target_02244f50();
extern int target_02245458();
extern int target_02245910();
extern void TransferAssertFailed();
extern void StartConnectionStage();

/* Rebuilds the player's user data: ov030 0x02245458(userData, gameCode)
 * (probably DWC_CreateUserData), 0x02245910(userData) and 0x02244f50 on
 * every friend record, then StartConnectionStage. Asserts the worker is
 * initialised and its buffers exist. */
void StartLocalConnectionStage(TransferWorker *worker)
{
  int i;

  if (worker->initialized == 0) {
    TransferAssertFailed(0x174c);
  }
  if (worker->userData == 0) {
    TransferAssertFailed(0x174d);
  }
  if (worker->scratchFriend == 0) {
    TransferAssertFailed(0x174e);
  }
  if (worker->friends == 0) {
    TransferAssertFailed(0x174f);
  }
  target_02245458(worker->userData, worker->config.gameCode);
  target_02245910(worker->userData);
  for (i = 0; i < (int)worker->friendCount; i = i + 1) {
    target_02244f50(&worker->friends[i]);
  }
  StartConnectionStage(worker);
  return;
}
