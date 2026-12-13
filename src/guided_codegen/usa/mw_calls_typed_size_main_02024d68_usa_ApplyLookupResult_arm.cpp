/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetFriendFromKey main_02024d68_usa_ApplyLookupResult
#define SetFriendAt target_02024db4
#define MakeFriendFromKey target_02024a88
/* NAMES END */
#include "wwdiy/transfer_worker.h"

/* A friend key as two words (u64), passed by value. */
struct FriendKey {
  int low, high;
};
extern "C" {
int MakeFriendFromKey(TransferWorker *, TransferFriend *, FriendKey *);
int SetFriendAt(TransferWorker *, TransferFriend *, int);
}

/* Puts the friend of a friend key into entry `index` of the friend list:
 * 2 (invalid) when the key is not valid, else SetFriendAt's result. */
extern "C" int SetFriendFromKey(TransferWorker *worker, FriendKey key, int index) {
  TransferFriend record;
  if (!MakeFriendFromKey(worker, &record, &key))
    return 2;
  return SetFriendAt(worker, &record, index);
}
