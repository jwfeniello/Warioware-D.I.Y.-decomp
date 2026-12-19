/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EndLevelStep main_02023524_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define TransferAssertFailed target_02020b8c
#define MarkLevelCommit target_020234d8
#define CommitQueuedStateTransitions target_02023464
/* NAMES END */
#include "wwdiy/transfer_calls.h"

extern TransferCallback gNoCallback;

/* A step routine has finished the move to the next level (`failed` 0) or
 * given it up (1): removes the routine and takes the new level, or empties
 * the queue. */
void EndLevelStep(TransferWorker *worker, int failed)
{
    if (worker->levelStepWaiting == 0) {
        TransferAssertFailed(0xEFC);
    }
    if (worker->levelStep.word[0] == 0) {
        TransferAssertFailed(0xEFD);
    }
    worker->levelStep = gNoCallback;
    worker->stepAbort = 0;
    MarkLevelCommit(worker, failed, TRANSFER_LEVEL_NONE);
    CommitQueuedStateTransitions(worker);
}
