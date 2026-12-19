/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyFriendRecords main_02021e3c_usa_CopySessionEntries
#define MI_CpuCopy8 target_020956d8
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/transfer_worker.h"
extern "C" void MI_CpuCopy8(const void *, void *, unsigned);
/* std::min as the matched code has it (a reference to the smaller one). */
static inline const unsigned &Lesser(const unsigned &a, const unsigned &b) {
  return a < b ? a : b;
}

/* Copies up to `count` friend records from the status snapshot into
 * `dst`, no more than the worker holds. Does nothing before the snapshot
 * exists or for a null `dst`. */
extern "C" void CopyFriendRecords(TransferWorker *worker, TransferFriend *dst,
                                   unsigned count) {
  if (worker->statusFriends && dst) {
    unsigned available = worker->friendCount;
    count = Lesser(available, count);
    if (count)
      MI_CpuCopy8(worker->statusFriends, dst, count * sizeof(TransferFriend));
  }
}
