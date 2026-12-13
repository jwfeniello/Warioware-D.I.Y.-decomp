/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CompactFriendList main_02024efc_usa_CompactEntryList
#define GetNetworkStatusFlags target_020249b4
#define MemCopyAsm target_020956d8
#define MI_CpuFill8 target_0209561c
/* NAMES END */
#include "wwdiy/transfer_worker.h"

extern "C" {
int target_02218f98();             /* probably DWC_CanChangeFriendList */
int GetNetworkStatusFlags(TransferFriend *);
void MemCopyAsm(void *, void *, unsigned), MI_CpuFill8(void *, int, unsigned);
}

/* Moves the valid friend records (GetNetworkStatusFlags bit 0) to the front
 * of the friend list, clearing the places they leave. friendOrder[i]
 * records where entry i came from (friendCount for an entry that stays
 * empty). Returns 0 when the list cannot change now. The byte offsets
 * (i * 12, kept in locals) are the retail shape; array indexing compiles
 * differently. */
extern "C" int CompactFriendList(TransferWorker *worker) {
  unsigned targetOffset;
  unsigned sourceOffset;
  if (!target_02218f98())
    return 0;
  for (int i = 0; i < (unsigned)worker->friendCount; ++i) {
    targetOffset = i * sizeof(TransferFriend);
    int valid = GetNetworkStatusFlags((TransferFriend *)((char *)worker->friends + targetOffset));
    worker->friendOrder[i] = i;
    if (!(valid & 1)) {
      worker->friendOrder[i] = worker->friendCount;
      for (int j = i + 1; j < (unsigned)worker->friendCount; ++j) {
        sourceOffset = j;
        sourceOffset = sourceOffset * sizeof(TransferFriend);
        if (GetNetworkStatusFlags((TransferFriend *)((char *)worker->friends + sourceOffset)) & 1) {
          MemCopyAsm((TransferFriend *)((char *)worker->friends + sourceOffset),
                     (TransferFriend *)((char *)worker->friends + targetOffset),
                     sizeof(TransferFriend));
          MI_CpuFill8((TransferFriend *)((char *)worker->friends + sourceOffset), 0,
                      sizeof(TransferFriend));
          worker->notice = 1;
          worker->noticeChanged = 1;
          worker->friendOrder[i] = j;
          break;
        }
      }
    }
  }
  return 1;
}
