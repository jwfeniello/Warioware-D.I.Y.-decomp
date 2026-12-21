#include "wwdiy/transfer_calls.h"

/* Takes the answered event off the head of the dialogue's queue.
 * `answer` (enum TransferAnswer) is only checked. */
void PopTransferEvent(TransferWorker *worker, int answer)
{
    int i;

    if (answer == TRANSFER_ANSWER_DONE + 1) {
        TransferAssertFailed(0x1299);
    }
    if (worker->eventKind[0] == TRANSFER_EVENT_NONE) {
        TransferAssertFailed(0x129A);
    }
    for (i = 0; i < TRANSFER_EVENT_SLOTS - 1; i++) {
        worker->eventKind[i] = worker->eventKind[i + 1];
        worker->eventValue[i] = worker->eventValue[i + 1];
    }
    worker->eventKind[TRANSFER_EVENT_SLOTS - 1] = TRANSFER_EVENT_NONE;
    worker->eventValue[TRANSFER_EVENT_SLOTS - 1] = 0;
}
