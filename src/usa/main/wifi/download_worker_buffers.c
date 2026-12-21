#include "wwdiy/transfer_calls.h"

typedef void *(*AllocateFunction)(unsigned size);
typedef void (*FreeFunction)(void *memory);

/* The storage's answer to the first half of a download by record: exactly
 * one record must be found; its field holds the id of the file. */
void OnDownloadFileId(int count, TransferField **rows, TransferWorker *worker)
{
    if (worker == 0) {
        TransferAssertFailed(0x1E4E);
    }
    if (count != 1) {
        return;
    }
    worker->downloadFileId = rows[0]->value;
    worker->downloadFound = 1;
}

/* The storage has downloaded a file: copies it to the buffer of the
 * request, whose size it must have exactly. */
void OnFileDownloaded(const void *data, int size, TransferWorker *worker)
{
    if (worker == 0) {
        TransferAssertFailed(0x1E64);
    }
    if (data == 0) {
        return;
    }
    if (worker->downloadSize != size) {
        TransferAssertFailed(0x1E69);
    }
    MI_CpuCopy8(data, (void *)worker->downloadBuffer, size);
}

/* Allocates a buffer with the game's allocator; it must succeed and give
 * memory aligned to 32 bytes. */
int AllocWorkerBuffer(TransferWorker *worker, unsigned size)
{
    AllocateFunction allocate;
    int buffer = 0;

    if (worker->config.allocate == 0) {
        TransferAssertFailed(0x2097);
    }
    allocate = (AllocateFunction)worker->config.allocate;
    if (allocate != 0) {
        buffer = (int)allocate(size);
    }
    if (buffer == 0) {
        TransferAssertFailed(0x209B);
    }
    if (buffer & 0x1F) {
        TransferAssertFailed(0x209C);
    }
    return buffer;
}

/* Frees a buffer with the game's free function. */
void FreeWorkerBuffer(TransferWorker *worker, void *buffer)
{
    FreeFunction release;

    if (worker->config.release == 0) {
        TransferAssertFailed(0x20A7);
    }
    if (buffer == 0) {
        TransferAssertFailed(0x20A8);
    }
    release = (FreeFunction)worker->config.release;
    if (release != 0 && buffer != 0) {
        release(buffer);
    }
}

/* The holder of the one Wi-Fi worker, created on first use. */
TransferWorker **GetOrCreateTransferWorker(void)
{
    TransferWorker **holder;

    if (gTransferWorkerHolder == 0) {
        holder = OperatorNew(sizeof(TransferWorker *));
        if (holder != 0) {
            holder = CreateTransferWorker(holder);
        }
        gTransferWorkerHolder = holder;
    }
    return gTransferWorkerHolder;
}

/* Stops and deletes the Wi-Fi worker and its holder, if there is one. */
void DeleteTransferWorker(void)
{
    TransferWorker *worker;
    TransferWorker **holder = gTransferWorkerHolder;

    if (holder == 0) {
        return;
    }
    if (holder != 0) {
        worker = *holder;
        if (worker != 0) {
            ReleaseWorkerResources(worker);
            OperatorDelete_02002878(worker);
        }
        OperatorDelete_02002878(holder);
    }
    gTransferWorkerHolder = 0;
}
