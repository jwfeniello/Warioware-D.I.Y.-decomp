/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OnFriendDeleted main_02024664_usa_m2c_records_members_sweep_sp2p4_natural
#define TransferAssertFailed target_02020b8c
/* NAMES END */
#include "wwdiy/transfer_calls.h"

/* DWC's callback when the login merged two entries for the same friend:
 * entry `index` was deleted, entry `keptIndex` stays. Notes that in
 * friendOrder and has the list saved. */
void OnFriendDeleted(int index, int keptIndex, TransferWorker *worker)
{
    if (worker->friendOrder == 0) {
        TransferAssertFailed(0x16D7);
    }
    if (index < 0 || index >= (int)worker->friendCount) {
        TransferAssertFailed(0x16D8);
    }
    if (keptIndex < 0 || keptIndex >= (int)worker->friendCount) {
        TransferAssertFailed(0x16D9);
    }
    if (index != worker->friendOrder[index]) {
        TransferAssertFailed(0x16DC);
    }
    worker->friendOrder[index] = keptIndex;
    worker->userDataDirty = 1;
    worker->userDataDirtyChanged = 1;
}
