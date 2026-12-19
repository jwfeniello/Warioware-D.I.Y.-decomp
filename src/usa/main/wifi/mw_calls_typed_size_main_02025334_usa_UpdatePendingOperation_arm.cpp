/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateNdOperation main_02025334_usa_UpdatePendingOperation
#define TransferAssertFailed target_02020b8c
#define RequestNdStop target_02025320
#define GetLastConnectionState target_0202324c
#define EndTransferOperation target_02020d9c
#define BeginNdCleanup target_020256ac
#define BeginOperationFinish target_02020ce8
#define EndNdCleanup target_020256e0
#define SetOperationRunning target_02020d3c
#define BeginNdCall target_02025620
#define BeginTransferOperation target_02020c98
#define FailNdCall target_02025678
#define OnNdCleanupDone target_020257b8
#define OnNdCallDone target_0202570c
/* NAMES END */
#include "wwdiy/transfer_worker.h"

typedef void (*Callback)();
/* TransferWorker.ndCall: the ND call whose callback is awaited. */
enum NdCall {
  ND_CALL_INIT = 0,     /* DWC_NdInitAsync */
  ND_CALL_COUNT = 1,    /* its success copies ndValue to ndCount */
  ND_CALL_LIST = 2,     /* its success sets ndListReady */
  ND_CALL_FILE = 3
};
#define ND_RESULT_STOP 6   /* a result that stops operation B without failing it */

/* The TransferOperation routines (wwdiy/transfer_worker.h): 0x02020c98
 * starts an operation, 0x02020d9c ends one. ov030, probably NitroDWC:
 * 0x02216a24 DWC_NdInitAsync(callback, gamecd, passwd), 0x02216b3c
 * DWC_NdCleanupAsync(callback). */
extern "C" {
void TransferAssertFailed(int), EndTransferOperation(TransferOperation *),
    BeginNdCleanup(TransferWorker *), BeginOperationFinish(TransferOperation *),
    EndNdCleanup(TransferWorker *), SetOperationRunning(TransferOperation *),
    RequestNdStop(TransferWorker *), BeginNdCall(TransferWorker *),
    BeginTransferOperation(TransferOperation *), FailNdCall(TransferWorker *),
    OnNdCleanupDone(), OnNdCallDone();
int target_02216b3c(Callback), GetLastConnectionState(TransferWorker *),
    target_02216a24(Callback, char *, char *);
}

/* Runs operation B, the Nintendo download (DWC_Nd*, probably), once an
 * update: finishes a pending DWC_NdCleanupAsync; on a stop request (or
 * once the game disabled the operation) starts the cleanup; takes the
 * result of the ND call in flight (ndCall) and records a failure; and,
 * when enabled and idle, with GetLastConnectionState (the level the
 * queue ends at) non-zero, no level step waiting, no level move queued
 * and nothing failed, starts DWC_NdInitAsync with the configured game
 * code and password. */
extern "C" void UpdateNdOperation(TransferWorker *worker) {
  TransferOperation *op = &worker->operationB;
  if (worker->errorState)
    worker->operationB.enabled = 0;
  if (op->finishing) {
    if (!worker->ndCleanupBusy)
      TransferAssertFailed(6866);
    if (!worker->ndCleanupDone)
      return;
    worker->ndCleanupBusy = 0;
    worker->ndCleanupDone = 0;
    EndTransferOperation(op);
    worker->operationBPending = 0;
    worker->ndStarted = 0;
  }
  if ((worker->operationBPending || (!op->enabled && op->running)) && !worker->ndBusy) {
    if (op->running) {
      if (worker->ndCleanupBusy)
        TransferAssertFailed(6890);
      BeginNdCleanup(worker);
      if (target_02216b3c(OnNdCleanupDone))
        BeginOperationFinish(op);
      else
        EndNdCleanup(worker);
    }
    if (op->idle)
      worker->operationBPending = 0;
    if (worker->operationBPending || (!op->enabled && op->running) || op->finishing)
      return;
  }
  if (op->finishing)
    TransferAssertFailed(6924);
  if (worker->ndBusy) {
    if (!worker->ndDone)
      return;
    worker->ndBusy = 0;
    worker->ndDone = 0;
    int stopped = worker->ndResult == ND_RESULT_STOP, bad = 0;
    if (worker->ndResult && !stopped)
      bad = 1;
    switch (worker->ndCall) {
    case ND_CALL_INIT:
      if (!op->started)
        TransferAssertFailed(6954);
      if (op->started) {
        SetOperationRunning(op);
        if (stopped)
          RequestNdStop(worker);
      }
      break;
    case ND_CALL_COUNT:
      if (!stopped && !bad)
        worker->ndCount = worker->ndValue;
      break;
    case ND_CALL_LIST:
      if (!stopped && !bad)
        worker->ndListReady = 1;
      break;
    case ND_CALL_FILE:
      if (!stopped && !bad) {
      }
      break;
    default:
      TransferAssertFailed(7008);
      break;
    }
    if (bad) {
      RequestNdStop(worker);
      worker->ndFailed = 1;
    }
  }
  if (op->enabled && op->idle && GetLastConnectionState(worker) && !worker->levelStepWaiting &&
      worker->levelQueue[0] == TRANSFER_LEVEL_NONE && !worker->ndFailed) {
    if (!worker->config.ndGameCode)
      TransferAssertFailed(7036);
    if (!worker->config.ndPassword)
      TransferAssertFailed(7037);
    BeginNdCall(worker);
    if (target_02216a24(OnNdCallDone, worker->config.ndGameCode, worker->config.ndPassword)) {
      worker->ndStarted = 1;
      BeginTransferOperation(op);
    } else
      FailNdCall(worker);
  }
}
