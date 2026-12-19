/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetFriendAt main_02024db4_usa_SetUniqueEntry
#define IsSameFriend target_02024aec
#define DeleteFriendAt target_02024eac
#define TransferAssertFailed target_02020b8c
#define GetFriendRecordFlags target_020249b4
#define MI_CpuCopy8 target_020956d8
/* NAMES END */
#include "wwdiy/transfer_worker.h"

/* Results as in FindOrInsertEntry: 0 done, 1 the list cannot change,
 * 2 invalid record, 5 the player's own record. */
extern "C" {
void TransferAssertFailed(int);
int target_02218f98();             /* probably DWC_CanChangeFriendList */
int GetFriendRecordFlags(TransferFriend *);
int IsSameFriend(TransferUserData *, TransferFriend *, TransferFriend *);
void DeleteFriendAt(TransferWorker *, unsigned), MI_CpuCopy8(void *, void *, unsigned);
}

/* Writes a friend record into entry `index` of the friend list, clearing
 * every other entry for the same player first (DeleteFriendAt), and
 * raises the notice. Refused like FindOrInsertEntry. */
/* friendCount is compared as a signed int; unsigned compares compile
 * differently. */
extern "C" int SetFriendAt(TransferWorker *worker, TransferFriend *entry, int index) {
  if (index < 0 || index >= (int)worker->friendCount)
    TransferAssertFailed(6368);
  if (!target_02218f98())
    return 1;
  if (!GetFriendRecordFlags(entry))
    return 2;
  if (IsSameFriend(worker->userData, worker->selfFriend, entry))
    return 5;
  for (unsigned i = 0; i < (unsigned)worker->friendCount; ++i)
    if (i != (unsigned)index &&
        IsSameFriend(worker->userData, &worker->friends[i], entry))
      DeleteFriendAt(worker, i);
  if (index >= 0 && index < (int)worker->friendCount) {
    MI_CpuCopy8(entry, &worker->friends[index], sizeof(TransferFriend));
    worker->notice = 1;
    worker->noticeChanged = 1;
    return 0;
  }
  return 2;
}
