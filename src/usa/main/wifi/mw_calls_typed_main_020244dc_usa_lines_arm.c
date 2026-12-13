/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoggedInLevelIdle main_020244dc_usa_lines
#define IsConnectionReady target_020250c4
#define PollErrorFlags target_0202359c
#define QueueStateTransition target_02023130
/* NAMES END */
#include "wwdiy/transfer_worker.h"

extern int PollErrorFlags();
int QueueStateTransition();
int IsConnectionReady();

/* Idle action of level 2 (logged in; table 0x020b79b8): after a
 * disconnecting error (errorState 2 or 4), once IsConnectionReady allows
 * it, takes the error flags, queues the move down to level 1 and drops a
 * session request. */
void LoggedInLevelIdle(TransferWorker *worker) {
    int state;
    int disconnect;

    state = worker->errorState;
    if (!((state != TRANSFER_ERROR_DISCONNECT) && (state != TRANSFER_ERROR_LOCAL_DISCONNECT))) {
        disconnect = TRANSFER_ERROR_LOCAL_DISCONNECT;
    } else {
        disconnect = TRANSFER_ERROR_NONE;
    }
    if (disconnect != TRANSFER_ERROR_LOCAL_DISCONNECT) {
        return;
    }
    if (IsConnectionReady(worker) == 0) {
        return;
    }
    PollErrorFlags(worker, 1, 0);
    QueueStateTransition(worker, TRANSFER_LEVEL_INTERNET);
    worker->sessionRequested = 0;
    worker->sessionArg = 0;
}
