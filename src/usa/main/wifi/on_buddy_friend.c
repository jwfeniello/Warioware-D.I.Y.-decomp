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
