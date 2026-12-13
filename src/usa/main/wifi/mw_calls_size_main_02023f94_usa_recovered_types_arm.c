/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DisconnectInternetStep main_02023f94_usa_recovered_types
#define ClearTransferFlagsBoth target_02025094
#define EndLevelStep target_02023524
#define PollErrorFlags target_0202359c
#define ClearTransferError target_02023970
#define UpdateErrorReported target_02023a14
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/transfer_worker.h"

/* Declared without types as in the matched source. */
 EndLevelStep();
 PollErrorFlags();
 ClearTransferError();
 UpdateErrorReported();
s32 ClearTransferFlagsBoth();
s32 target_022162bc();

/* The step routine of the move from level 1 to level 0 (going offline),
 * run every update. Polls the error flags; while an error is being
 * cancelled it waits. Once ClearTransferFlagsBoth reports both operations
 * stopped, it cleans the internet connection up (ov030 0x022162bc,
 * probably the asynchronous DWC cleanup, returning 1 when finished) and
 * clears a reported error if a session had been requested; when the
 * connection is down it ends the move as done and clears the online and
 * session flags. */
void DisconnectInternetStep(TransferWorker *worker) {
    s32 poll;
    s32 cleanedUp;

    poll = PollErrorFlags(worker, 1, 1);
    switch (poll) {
    case 2:
        return;
    default: case 3:
    case 1:
        if (ClearTransferFlagsBoth(worker) == 0) {
            return;
        }
        if (worker->inetStarted != 0) {
            if (target_022162bc() == 1) {
                cleanedUp = 1;
            } else {
                cleanedUp = 0;
            }
            if (cleanedUp != 0) {
                worker->inetStarted = 0U;
                if (worker->sessionRequested != 0) {
                    if (worker->errorState != TRANSFER_ERROR_NONE) {
                        ClearTransferError(worker);
                    }
                    worker->sessionRequested = 0U;
                    return;
                }
            }
            return;
        }
        EndLevelStep(worker, 0);
        worker->shutdownRequested = 0;
        worker->sessionRequested = 0U;
        worker->sessionArg = 0;
        UpdateErrorReported(worker);
        return;
    }
}
