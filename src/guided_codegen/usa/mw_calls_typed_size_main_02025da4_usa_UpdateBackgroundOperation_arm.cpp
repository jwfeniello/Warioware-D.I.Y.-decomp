/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateRankingOperation main_02025da4_usa_UpdateBackgroundOperation
#define StartNetworkRequestIfReadyC target_020258d0
#define StartNetworkTransfer target_02025bb8
#define SetLocalTransferError target_020239dc
#define TransferAssertFailed target_02020b8c
#define FinishPendingOperation target_02020ce8
#define EndTransferOperation target_02020d9c
#define BeginTransferOperation target_02020c98
#define FinishPendingOperationChecked target_02020d3c
/* NAMES END */
#include "wwdiy/transfer_worker.h"

/* The 12-byte record StartNetworkRequestIfReadyC takes (rankNextRecord). */
struct RankRecord {
  int id, type, value;
};
/* States 0x0224aa14 returns (probably DWC_RnkGetState); only 2 and 3 are
 * acted on. */
#define RANK_STATE_BUSY 2       /* a call runs: give up after RANK_TIMEOUT updates */
#define RANK_STATE_FAILED 3
#define RANK_TIMEOUT 7200
/* rankNextRecord as a RankRecord; a local pointer to it compiles
 * differently. */
#define NEXT_RECORD ((RankRecord *)worker->rankNextRecord)
/* TransferWorker.rankCall */
#define RANK_CALL_PLAIN 1
#define RANK_CALL_TWO_STEP 2    /* then StartNetworkRequestIfReadyC */
#define RANK_CALL_THEN_TRANSFER 3 /* then StartNetworkTransfer */

/* ov030, probably NitroDWC's ranking: 0x0224a9f4 DWC_RnkProcess,
 * 0x0224aa14 DWC_RnkGetState, 0x0224aa34 the call's result (1 success),
 * 0x0224a99c DWC_RnkShutdown, 0x0224a894 DWC_RnkInitialize(initdata,
 * userData). */
extern "C" {
void target_0224a9f4(), TransferAssertFailed(int);
int target_0224aa14(), target_0224aa34(), target_0224a99c(),
    target_0224a894(const char *, TransferUserData *);
void StartNetworkRequestIfReadyC(TransferWorker *, int, int, RankRecord *, int),
    StartNetworkTransfer(TransferWorker *, int, int, int), SetLocalTransferError(TransferWorker *, int, int);
void FinishPendingOperation(TransferOperation *), EndTransferOperation(TransferOperation *),
    BeginTransferOperation(TransferOperation *), FinishPendingOperationChecked(TransferOperation *);
}

/* Runs operation C once an update, probably the DWC ranking library: it
 * processes the library, fails the operation on an error, on state 3, or
 * when a call stays busy RANK_TIMEOUT updates; a finished call of kind 2
 * or 3 starts its second request. When the game disabled the operation it
 * shuts the library down (local error 4 when that fails); when enabled,
 * idle, logged in and no level step or move is pending, it initialises it
 * with rankInitData and the user data. */
/* updatesSeen is unsigned; the signed compare of the timeout needs the
 * cast. */
extern "C" void UpdateRankingOperation(TransferWorker *worker) {
  TransferOperation *op = &worker->operationC;
  int failed = 0;
  target_0224a9f4();
  if (worker->errorState)
    failed = 1;
  switch (target_0224aa14()) {
  case 0:
  case 1:
    break;
  case RANK_STATE_BUSY:
    if (!failed) {
      if (worker->rankCall && (int)worker->updatesSeen - worker->rankStartTime >= RANK_TIMEOUT)
        failed = 1;
      else
        return;
    }
    break;
  case RANK_STATE_FAILED:
    failed = 1;
    break;
  default:
    break;
  }
  if (failed) {
    worker->operationC.enabled = 0;
    worker->rankFailed = 1;
    worker->rankCall = 0;
  }
  if (worker->rankCall) {
    int status = target_0224aa34();
    int old = worker->rankFailed;
    int call = worker->rankCall;
    worker->rankFailed = (status != 1 || old);
    worker->rankCall = 0;
    switch (call) {
    case RANK_CALL_PLAIN:
      break;
    case RANK_CALL_TWO_STEP:
      if (!worker->rankFailed) {
        NEXT_RECORD->id = worker->rankNextId;
        NEXT_RECORD->type = 2;
        NEXT_RECORD->value = worker->rankNextValue;
        StartNetworkRequestIfReadyC(worker, worker->rankNextA, worker->rankNextB, NEXT_RECORD, 1);
        if (worker->rankCall)
          return;
      }
      break;
    case RANK_CALL_THEN_TRANSFER:
      if (!worker->rankNextAllowed)
        worker->rankFailed = 1;
      if (!worker->rankFailed)
        StartNetworkTransfer(worker, worker->rankNextArg, worker->rankNextX, worker->rankNextY);
      break;
    default:
      TransferAssertFailed(7670);
      break;
    }
  }
  if (!op->enabled && op->running) {
    if (target_0224a99c())
      SetLocalTransferError(worker, 4, 7692);
    FinishPendingOperation(op);
    EndTransferOperation(op);
  }
  if (op->enabled && op->idle && worker->loggedIn && !worker->levelStepWaiting &&
      worker->levelQueue[0] == TRANSFER_LEVEL_NONE) {
    if (!target_0224a894(worker->config.rankInitData, worker->userData)) {
      BeginTransferOperation(op);
      FinishPendingOperationChecked(op);
    } else
      SetLocalTransferError(worker, 4, 7717);
  }
}
