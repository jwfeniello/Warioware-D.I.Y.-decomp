#include "wwdiy/transfer_calls.h"

void OpenConnectDialogue(TransferWorker *worker);          /* OpenConnectDialogue */
void OpenDisconnectDialogue(TransferWorker *worker, int ask); /* OpenDisconnectDialogue */

/* Storage command 4: only checks that a request could start. */
void StartStorageCheck(TransferWorker *worker)
{
    CanStartStorageRequest(worker);
}

/* The free function the worker gives to ov030 (InitTransferWorker, with
 * AllocFromTransferWorker); `category` is not used. */
void FreeFromTransferWorker(int category, void *memory)
{
    FreeWorkerBuffer(*gTransferWorkerHolder, memory);
}

/* ---- The game's calls, through the worker's holder ---- */

/* One update of the worker, each frame. */
void Transfer_Update(TransferWorker **holder)
{
    RequestWorkerUpdate(*holder);
}

/* Stops the worker and frees its buffers. */
void Transfer_Release(TransferWorker **holder)
{
    ReleaseWorkerResources(*holder);
}

/* Starts the dialogue that leaves Nintendo WFC. */
void Transfer_OpenDisconnectDialogue(TransferWorker **holder, int ask)
{
    OpenDisconnectDialogue(*holder, ask);
}

/* Whether an error is ready to be shown that the game has not answered. */
int Transfer_HasReportedError(TransferWorker **holder)
{
    TransferWorker *worker = *holder;

    if (worker->statusErrorReported != 0 && worker->reqCancelError == 0) {
        return 1;
    }
    return 0;
}

/* Whether there is an error, perhaps not ready to be shown yet, that the
 * game has not answered. */
int Transfer_HasError(TransferWorker **holder)
{
    TransferWorker *worker = *holder;

    if (worker->statusHasError != 0 && worker->reqCancelError == 0) {
        return 1;
    }
    return 0;
}

/* Starts the dialogue that connects to Nintendo WFC. */
void Transfer_OpenConnectDialogue(TransferWorker **holder)
{
    OpenConnectDialogue(*holder);
}
