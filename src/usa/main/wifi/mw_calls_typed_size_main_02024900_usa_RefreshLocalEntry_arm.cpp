/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshOwnFriendData main_02024900_usa_RefreshLocalEntry
#define TransferAssertFailed target_02020b8c
#define MI_CpuCopy8 target_020956d8
/* NAMES END */
#include "wwdiy/transfer_worker.h"

/* ov030, probably NitroDWC's account calls: 0x02245694
 * DWC_CreateFriendKey(userData), 0x022456c8 DWC_CreateFriendKeyToken,
 * 0x02245704 DWC_CreateExchangeToken. */
extern "C" {
void TransferAssertFailed(int);
void MI_CpuCopy8(void *, void *, unsigned);
unsigned long long target_02245694(TransferUserData *);
void target_022456c8(TransferFriend *, unsigned long long),
    target_02245704(TransferUserData *, TransferFriend *);
}

/* Rebuilds the player's own friend records from the user data: selfFriend
 * from the own friend key, or, without a key, an exchange token (also
 * copied to scratchFriend, and selfIsToken set); pendingFriend always gets
 * an exchange token. */
extern "C" void RefreshOwnFriendData(TransferWorker *worker) {
  if (!worker->initialized)
    TransferAssertFailed(6009);
  if (!worker->userData)
    TransferAssertFailed(6010);
  if (!worker->selfFriend)
    TransferAssertFailed(6011);
  worker->ownFriendKey = target_02245694(worker->userData);
  if (worker->ownFriendKey)
    target_022456c8(worker->selfFriend, worker->ownFriendKey);
  else {
    target_02245704(worker->userData, worker->selfFriend);
    MI_CpuCopy8(worker->selfFriend, worker->scratchFriend, sizeof(TransferFriend));
    worker->selfIsToken = 1;
  }
  target_02245704(worker->userData, worker->pendingFriend);
}
