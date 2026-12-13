/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OnBuddyFriend main_02024700_usa_ghidra_stack
#define TransferAssertFailed target_02020b8c
/* NAMES END */
#include "wwdiy/transfer_worker.h"

extern void TransferAssertFailed();

/* DWC_SetBuddyFriendCallback's callback (index, param): a friend became a
 * mutual friend; raises the notice for the game. */
void OnBuddyFriend(int index, TransferWorker *worker)
{
  if (worker == 0) {
    TransferAssertFailed(0x16ef);
  }
  worker->notice = 1;
  worker->noticeChanged = 1;
  return;
}
