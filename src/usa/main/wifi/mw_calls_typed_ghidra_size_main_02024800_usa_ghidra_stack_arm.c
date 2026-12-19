/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartLocalConnectionStage main_02024800_usa_ghidra_stack
#define TransferAssertFailed target_02020b8c
#define MarkUserDataDirty target_020248b0
#define DWC_ClearBuddyFlagFriendData target_02244f50
#define DWC_ReportUserData target_02245910
/* NAMES END */
#include "wwdiy/transfer_worker.h"

extern int DWC_ClearBuddyFlagFriendData();
extern int target_02245458();
extern int DWC_ReportUserData();
extern void TransferAssertFailed();
extern void MarkUserDataDirty();

/* Rebuilds the player's user data: ov030 0x02245458(userData, gameCode)
 * (probably DWC_CreateUserData), 0x02245910(userData) and 0x02244f50 on
 * every friend record, then MarkUserDataDirty. Asserts the worker is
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
  DWC_ReportUserData(worker->userData);
  for (i = 0; i < (int)worker->friendCount; i = i + 1) {
    DWC_ClearBuddyFlagFriendData(&worker->friends[i]);
  }
  MarkUserDataDirty(worker);
  return;
}
