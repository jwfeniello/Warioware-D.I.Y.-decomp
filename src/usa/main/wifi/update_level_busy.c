#include "wwdiy/transfer_calls.h"

/* Updates levelBusy: whether the worker is on its way to another level. */
void UpdateLevelBusy(TransferWorker *worker)
{
    signed char busy = !(worker->levelStepWaiting == 0
                         && worker->levelQueue[0] == TRANSFER_LEVEL_NONE);

    worker->levelBusy = busy;
}
