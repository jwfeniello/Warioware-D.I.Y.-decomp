/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AddFriend main_02024bf8_usa_FindOrInsertEntry
#define GetNetworkStatusFlags target_020249b4
#define IsSameFriend target_02024aec
#define TransferAssertFailed target_02020b8c
#define MemCopyAsm target_020956d8
/* NAMES END */
#include "wwdiy/transfer_worker.h"

/* Results of the friend list edits (AddFriend, SetUniqueEntry),
 * reported to the game as statusFriendResult. */
enum FriendEditResult {
  FRIEND_EDIT_DONE = 0,
  FRIEND_EDIT_LOCKED = 1,       /* the friend list cannot change now */
  FRIEND_EDIT_INVALID = 2,      /* the record is empty or invalid */
  FRIEND_EDIT_FULL = 3,         /* no free entry */
  FRIEND_EDIT_KNOWN = 4,        /* already in the list */
  FRIEND_EDIT_SELF = 5          /* the player's own record */
};

extern "C" {
void TransferAssertFailed(int);
int target_02218f98();             /* probably DWC_CanChangeFriendList */
int GetNetworkStatusFlags(TransferFriend *);
int IsSameFriend(TransferUserData *, TransferFriend *, TransferFriend *);
void MemCopyAsm(void *, void *, unsigned);
}

/* Adds a friend record to the friend list: refused while the list cannot
 * change, for an empty record (GetNetworkStatusFlags 0) or for the
 * player's own record; a player already in the list returns its index.
 * Otherwise it takes entry `index` when that one is empty (index >= 0)
 * or the first empty entry, raises the notice and returns its index in
 * `outIndex`. With `probe` set nothing is written. */
/* friendCount is compared as a signed int; unsigned compares compile
 * differently. */
extern "C" int AddFriend(TransferWorker *worker, TransferFriend *entry,
                                 int *outIndex, int index, unsigned char probe) {
  if (!target_02218f98())
    return FRIEND_EDIT_LOCKED;
  if (!GetNetworkStatusFlags(entry))
    return FRIEND_EDIT_INVALID;
  if (IsSameFriend(worker->userData, worker->selfFriend, entry))
    return FRIEND_EDIT_SELF;
  for (int i = 0; i < (int)worker->friendCount; ++i)
    if (IsSameFriend(worker->userData, &worker->friends[i], entry)) {
      if (outIndex)
        *outIndex = i;
      return FRIEND_EDIT_KNOWN;
    }
  if (index >= 0) {
    if (index >= (int)worker->friendCount)
      TransferAssertFailed(6306);
    if (index >= (int)worker->friendCount || GetNetworkStatusFlags(&worker->friends[index]))
      index = -1;
  } else {
    for (int i = 0; i < (int)worker->friendCount; ++i)
      if (!GetNetworkStatusFlags(&worker->friends[i])) {
        index = i;
        break;
      }
  }
  if (index >= 0 && index < (int)worker->friendCount) {
    if (!probe) {
      MemCopyAsm(entry, &worker->friends[index], sizeof(TransferFriend));
      worker->notice = 1;
      worker->noticeChanged = 1;
    }
    if (outIndex)
      *outIndex = index;
    return FRIEND_EDIT_DONE;
  }
  return FRIEND_EDIT_FULL;
}
