#include "wwdiy/transfer_calls.h"

/* Member function pointers to the two step routines. */
#define gDisconnectInternetStep target_020c0b30
#define gConnectInternetStep target_020c0b38
extern TransferCallback gDisconnectInternetStep;
extern TransferCallback gConnectInternetStep;

/* Starts the move from offline to the internet level; returns 1: the step
 * routine ends it. */
int StartConnectInternet(TransferWorker *worker)
{
    SetLevelStep(worker, gConnectInternetStep);
    worker->sessionArg = 0;
    worker->errorNeedsShutdown = 0;
    worker->errorClearable = 0;
    return 1;
}

/* Starts the move from the internet level to offline. */
int StartDisconnectInternet(TransferWorker *worker)
{
    worker->inetConnected = 0;
    SetLevelStep(worker, gDisconnectInternetStep);
    return 1;
}
