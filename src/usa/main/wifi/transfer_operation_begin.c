#include "wwdiy/transfer_calls.h"

/* The life of an operation of the worker: idle, started, running,
 * finishing, idle (TransferOperation). Each routine makes one change and
 * checks the state before it. */

/* Idle to started. */
void BeginTransferOperation(TransferOperation *operation)
{
    if (operation->idle == 0) {
        TransferAssertFailed(0x1A8);
    }
    if (operation->finishing != 0) {
        TransferAssertFailed(0x1A9);
    }
    if (operation->running == 0) {
        operation->idle = 0;
        operation->started = 1;
    }
}

/* Running to finishing. */
void BeginOperationFinish(TransferOperation *operation)
{
    if (operation->running == 0) {
        TransferAssertFailed(0x1B6);
    }
    if (operation->started != 0) {
        TransferAssertFailed(0x1B7);
    }
    if (operation->idle == 0) {
        operation->running = 0;
        operation->finishing = 1;
    }
}
