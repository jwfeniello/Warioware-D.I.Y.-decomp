/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConnectInternetStep main_02023de0_usa_refined
#define EndLevelStep target_02023524
#define DWC_CleanupInet target_02216230
#define PollErrorFlags target_0202359c
#define DWC_CheckInet target_02215ee8
#define DWC_GetInetStatus target_0221605c
#define DWC_CleanupInetAsync target_022162bc
#define ClearTransferError target_02023970
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#include "wwdiy/transfer_worker.h"

#define DWC_POWER_MODE 1               /* DWC_InitInetEx's powerMode argument */

M2C_UNK target_02215d24();
M2C_UNK target_02215d88();
M2C_UNK target_02215dd8();
M2C_UNK DWC_CleanupInet();
extern s32 EndLevelStep();
extern s32 PollErrorFlags();
s32 DWC_CheckInet();
s32 DWC_GetInetStatus();
s32 DWC_CleanupInetAsync();
void ClearTransferError();

/* The step routine of the move from level 0 to level 1 (connecting to the
 * internet), run every update. The ov030 routines are probably DWC's
 * connection calls: 0x02215d24 DWC_InitInetEx, 0x02215d88
 * DWC_SetAuthServer, 0x02215dd8 DWC_ConnectInetAsync, 0x02215ee8 the
 * connected check, 0x0221605c the status, 0x02216230 and 0x022162bc the
 * cleanup. Once connected (and not aborting) it marks inetConnected and
 * ends the move as done. An error that needs a shutdown makes it abort:
 * it tears the started connection down and ends the move as failed. A
 * clearable error is cancelled. Otherwise it starts the connection once. */
void ConnectInternetStep(TransferWorker *worker) {
    u8 aborting;
    u8 started;
    s32 outcome;
    s32 notStarted;
    s32 poll;
    s32 finished;                      /* nothing more to do this update */

    started = worker->inetStarted;
    aborting = worker->stepAbort;
    if (started == 0) {
        notStarted = 1;
    } else {
        notStarted = 0;
    }
    if ((started != 0) && (DWC_CheckInet() != 0) && (aborting == 0)) {
        worker->inetConnected = 1;
        EndLevelStep(worker, 0);
        return;
    }
    poll = 1;
    outcome = 0;
    finished = 1;
    if (worker->errorNeedsShutdown != 0) {
        outcome = 1;
    } else if (worker->errorClearable != 0) {
        if (worker->errorState == TRANSFER_ERROR_NONE) {
            outcome = 3;
        } else {
            outcome = 2;
            ClearTransferError(worker);
        }
    }
    switch (outcome) {
    case 2:
        break;
    case 1:
        aborting = 1;
        worker->stepAbort = 1U;
        finished = 0;
        break;
    case 3:
        if (DWC_CleanupInetAsync() != 0) {
            worker->inetStarted = 0U;
        } else {
            poll = 0;
        }
        break;
    default:
        poll = 0;
        finished = 0;
        break;
    }
    if (poll != 0) {
        PollErrorFlags(worker, 1, 1);
    }
    if (finished != 0) {
        return;
    }
    if (notStarted != 0) {
        if ((aborting == 0) && (worker->inetStarted == 0)) {
            target_02215d24(worker->inetControl, worker->config.dmaNo, DWC_POWER_MODE, worker->config.sslPriority);
            target_02215d88(2);
            target_02215dd8();
            worker->inetStarted = 1U;
        }
    }
    if (aborting == 0) {
        return;
    }
    if ((worker->inetStarted != 0) && (DWC_GetInetStatus() != 2)) {
        DWC_CleanupInet();
        worker->inetStarted = 0U;
    }
    if (worker->inetStarted != 0) {
        return;
    }
    EndLevelStep(worker, 1);
    worker->shutdownRequested = 0;
}
