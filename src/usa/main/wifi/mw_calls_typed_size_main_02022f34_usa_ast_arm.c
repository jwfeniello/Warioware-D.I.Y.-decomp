/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetTransferConnectionState main_02022f34_usa_ast
#define gNoCallback target_020bfc00
/* NAMES END */
#include "wwdiy/transfer_worker.h"

extern TransferCallback gNoCallback;

/* Resets the level machine and the connection fields: level 0 with an
 * empty queue and no step routine, link state 0, and the flags and
 * counters of 0xF60-0x104C cleared (0xFE0 set to 4). The operation
 * records and the error fields are not touched. */
void ResetTransferConnectionState(TransferWorker *worker)
{
  int i;
  worker->level = TRANSFER_LEVEL_OFFLINE;
  for (i = 0; i < TRANSFER_LEVEL_QUEUE_SIZE; i++)
    worker->levelQueue[i] = TRANSFER_LEVEL_NONE;
  worker->levelStepWaiting = 0;
  worker->levelCommit = 0;
  worker->levelCommitClears = 0;
  worker->levelBusy = 0;
  worker->shutdownRequested = 0;
  worker->stepAbort = 0;
  worker->inetStarted = 0;
  worker->inetConnected = 0;
  worker->friendsMatchRunning = 0;
  worker->unknownF69 = 0;
  worker->unknownF6A = 0;
  worker->unknownF6B = 0;
  worker->updateRequests = 0;
  worker->updatesSeen = 0;
  worker->sessionRequested = 0;
  worker->sessionArg = 0;
  worker->levelStep = gNoCallback;
  worker->linkState = 0;
  worker->operationBPending = 0;
  worker->unknownFC7 = 0;
  worker->unknownFC8 = 0;
  worker->unknownFCC = 0;
  worker->unknownFD0 = 0;
  worker->unknownFD4 = 0;
  worker->unknownFD8 = 0;
  worker->unknownFDC = 0;
  worker->unknownFDD = 0;
  worker->unknownFDE = 0;
  worker->unknownFE0 = 4;
  worker->unknownFE4 = 0;
  worker->unknownFE8 = 0;
  worker->unknownFE9 = 0;
  worker->unknownFF0 = 0;
  worker->unknownFF4 = 0;
  worker->unknownFF8[0] = 0;
  worker->unknownFF8[1] = 0;
  worker->unknownFF8[2] = 0;
  worker->unknownFF8[3] = 0;
  worker->unknownFF8[4] = 0;
  worker->unknownFF8[5] = 0;
  worker->unknownFF8[6] = 0;
  worker->unknownFF8[7] = 0;
  worker->unknown1028 = 0;
  worker->unknown102C = 0;
  worker->unknown1030 = 0;
  worker->unknown1034 = 0;
  worker->unknown1038 = 0;
  worker->unknown103C = 0;
  worker->slots[0].busy = 0;
  worker->slots[0].active = 0;
  worker->slots[0].value = 0;
  worker->slots[1].busy = 0;
  worker->slots[1].active = 0;
  worker->slots[1].value = 0;
}
