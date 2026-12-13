/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MakeFriendFromKey main_02024a88_usa_ghidra_stack
#define IsFriendKeyValid target_02024a1c
#define TransferAssertFailed target_02020b8c
/* NAMES END */
#include "wwdiy/transfer_worker.h"

extern int IsFriendKeyValid();
extern int target_022456c8();      /* probably DWC_CreateFriendKeyToken(friend, u64 key) */
extern void TransferAssertFailed();

typedef struct FriendKey {
  unsigned int low;
  unsigned int high;
} FriendKey;

/* Makes the friend record of a friend key: 0 when there is no record or
 * key or the key is not valid (IsFriendKeyValid), else fills `out` with
 * the key's token and returns 1. */
int MakeFriendFromKey(TransferWorker *worker, TransferFriend *out, FriendKey *key)
{
  if (worker->initialized == 0) {
    TransferAssertFailed(0x1804);
  }
  if (key == 0 || out == 0) {
    return 0;
  }
  if (IsFriendKeyValid(worker, key) == 0) {
    return 0;
  }
  target_022456c8(out, key->low, key->high);
  return 1;
}
