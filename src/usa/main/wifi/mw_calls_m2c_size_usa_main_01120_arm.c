/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CanStartStorageRequest main_02025d0c_usa_m2c
#define TransferAssertFailed target_02020b8c
/* NAMES END */
#include "wwdiy/transfer_calls.h"

/* Whether a storage request can start: the storage runs, no request is
 * under way and no failure waits for the game. If not, the request counts
 * as failed. Each refusal is written out as in the retail code. */
int CanStartStorageRequest(TransferWorker *worker)
{
    if (worker->storageCall != TRANSFER_STORAGE_IDLE) {
        TransferAssertFailed(0x1D33);
    }
    if (worker->operationC.running == 0) {
        worker->storageCall = TRANSFER_STORAGE_IDLE;
        worker->storageFailed = 1;
        return 0;
    }
    if (worker->storageCall != TRANSFER_STORAGE_IDLE) {
        worker->storageCall = TRANSFER_STORAGE_IDLE;
        worker->storageFailed = 1;
        return 0;
    }
    if (worker->storageFailed != 0) {
        worker->storageCall = TRANSFER_STORAGE_IDLE;
        worker->storageFailed = 1;
        return 0;
    }
    return 1;
}
