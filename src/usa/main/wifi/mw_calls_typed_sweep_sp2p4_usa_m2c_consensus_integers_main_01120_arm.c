/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateLevelBusy main_020262cc_usa_m2c_consensus_integers_sweep_sp2p4_boolean
/* NAMES END */
#include "wwdiy/transfer_calls.h"

/* Updates levelBusy: whether the worker is on its way to another level. */
void UpdateLevelBusy(TransferWorker *worker)
{
    signed char busy = !(worker->levelStepWaiting == 0
                         && worker->levelQueue[0] == TRANSFER_LEVEL_NONE);

    worker->levelBusy = busy;
}
