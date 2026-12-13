/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FindFriendIndex main_02022044_usa_FindWorkerRecordIndex
#define IsSameFriend target_02024aec
#define GetNetworkStatusFlags target_020249b4
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/transfer_worker.h"
extern "C" {
int GetNetworkStatusFlags(int);
int IsSameFriend(TransferUserData *, TransferFriend *, int);
}

/* Finds the friend in the status snapshot that matches `key` (probably a
 * friend code or token; IsSameFriend compares with the user data
 * at hand). Returns -1 for a key GetNetworkStatusFlags rejects, for the
 * player's own record, or when no friend matches. */
extern "C" int FindFriendIndex(TransferWorker *worker, int key) {
  if (!GetNetworkStatusFlags(key))
    return -1;
  if (IsSameFriend(worker->statusUserData, worker->selfFriend, key))
    return -1;
  for (int i = 0; i < (int)worker->friendCount; ++i)
    if (IsSameFriend(worker->statusUserData, worker->statusFriends + i, key))
      return i;
  return -1;
}
