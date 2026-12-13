/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsFriendKeyValid main_02024a1c_usa_ghidra_stack
#define TransferAssertFailed target_02020b8c
/* NAMES END */
#include "wwdiy/transfer_worker.h"

extern int target_02245088();      /* probably DWC_CheckFriendKey(userData, u64 key) */
extern void TransferAssertFailed();

/* A friend key as two words (u64). */
typedef struct FriendKey {
  unsigned int low;
  unsigned int high;
} FriendKey;

/* Game side: whether `key` is a valid friend key for the player's user
 * data (the status copy, statusUserData); 0 for no key. */
int IsFriendKeyValid(TransferWorker *worker, FriendKey *key)
{
  if (worker->initialized == 0) {
    TransferAssertFailed(0x17d1);
  }
  if (worker->statusUserData == 0) {
    TransferAssertFailed(0x17d2);
  }
  if (key == 0) {
    return 0;
  }
  return (unsigned int)(target_02245088(worker->statusUserData, key->low, key->high) != 0);
}
