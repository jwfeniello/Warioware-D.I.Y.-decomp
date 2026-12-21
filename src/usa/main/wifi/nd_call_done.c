#include "wwdiy/transfer_calls.h"

/* The download library's callback: a call has ended. Keeps its kind and
 * result for UpdateNdOperation; ignored when no call waits. */
void OnNdCallDone(int call, int result)
{
    TransferWorker *worker = *gTransferWorkerHolder;

    if (worker == 0) {
        return;
    }
    if (worker->ndDone != 0) {
        return;
    }
    if (worker->ndBusy == 0) {
        return;
    }
    if (worker == 0) {
        TransferAssertFailed(0x1BDC);
    }
    if (worker->initialized == 0) {
        TransferAssertFailed(0x1BDD);
    }
    if (worker->ndBusy == 0) {
        TransferAssertFailed(0x1BDE);
    }
    if (worker->ndDone != 0) {
        TransferAssertFailed(0x1BDF);
    }
    worker->ndDone = 1;
    worker->ndCall = call;
    worker->ndResult = result;
}

/* The download library's callback: its cleanup has ended. */
void OnNdCleanupDone(void)
{
    TransferWorker *worker = *gTransferWorkerHolder;

    if (worker == 0) {
        TransferAssertFailed(0x1BF0);
    }
    if (worker->initialized == 0) {
        TransferAssertFailed(0x1BF1);
    }
    if (worker->ndCleanupBusy == 0) {
        TransferAssertFailed(0x1BF2);
    }
    if (worker->ndCleanupDone != 0) {
        TransferAssertFailed(0x1BF3);
    }
    if (worker != 0) {
        worker->ndCleanupDone = 1;
    }
}
