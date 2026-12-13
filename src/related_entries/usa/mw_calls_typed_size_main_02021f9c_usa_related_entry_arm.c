/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsFriendRecordValid main_02021f9c_usa_related_entry
#define TransferAssertFailed target_02020b8c
/* NAMES END */
typedef unsigned char u8;
typedef unsigned int u32;
#include "wwdiy/transfer_worker.h"

void TransferAssertFailed(int line);
int target_02244e78(const TransferFriend *entry);

/* Whether friend `index` of the status snapshot is a valid record (ov030
 * 0x02244e78, probably DWC_IsValidFriendData). Stops (TransferAssertFailed does
 * not return) before the snapshot exists or on an index out of range. */
int IsFriendRecordValid(TransferWorker *worker, u32 index) {
    if (worker->statusFriends == 0 || index >= worker->friendCount) {
        TransferAssertFailed(0x7ff);
    }
    return target_02244e78(&worker->statusFriends[index]) != 0;
}
