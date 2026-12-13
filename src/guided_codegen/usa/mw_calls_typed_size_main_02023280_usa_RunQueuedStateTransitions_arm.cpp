/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunQueuedStateTransitions main_02023280_usa_RunQueuedStateTransitions
#define TransferAssertFailed target_02020b8c
#define gTransferLevelIdleActions target_020b79b8
#define LookupLevelMoveStart target_02023050
#define MarkLevelCommit target_020234d8
#define CommitQueuedStateTransitions target_02023464
#define UpdateStateBusyFlag target_020262cc
/* NAMES END */
#include "wwdiy/transfer_worker.h"

/* A move start routine: 0 the move is done, 1 wait (a step routine was
 * installed and will end it), 2 the move failed. */
typedef int (TransferWorker::*TransferStep)();
/* A routine to run every update while the worker rests at `level`. */
struct LevelIdleAction {
  int level;
  TransferStep run;
};
/* 0x020b79b8: level 1 0x02024488, level 2 0x020244dc. */
struct LevelIdleActions {
  LevelIdleAction list[2];
};
extern "C" {
extern LevelIdleActions gTransferLevelIdleActions;
TransferStep LookupLevelMoveStart(TransferWorker *, int, int);
void TransferAssertFailed(int), MarkLevelCommit(TransferWorker *, int, int),
    CommitQueuedStateTransitions(TransferWorker *), UpdateStateBusyFlag(TransferWorker *);
}

/* The head of the level queue, read as volatile: a plain read compiles
 * differently. */
#define QUEUE_HEAD(worker) (((volatile int *)(worker)->levelQueue)[0])

/* Starts the queued moves one after another: looks up the start routine
 * for the move to the head of the queue (a missing one is a fatal stop;
 * TransferAssertFailed does not return) and runs it. A move that is done
 * moves the worker to the next level; one that failed empties the queue
 * and ends the loop; one that waits ends the loop until its step routine
 * finishes. When nothing is pending, runs the idle routine of the current
 * level. */
extern "C" void RunQueuedStateTransitions(TransferWorker *worker) {
  LevelIdleActions actions = gTransferLevelIdleActions;
  int stop = 0;
  while (!worker->levelStepWaiting && QUEUE_HEAD(worker) != TRANSFER_LEVEL_NONE) {
    stop = 0;
    TransferStep start = LookupLevelMoveStart(worker, worker->level, QUEUE_HEAD(worker));
    if (!start)
      TransferAssertFailed(3680);
    if (start) {
      worker->stepAbort = 0;
      stop = (worker->*start)();
    }
    worker->levelStepWaiting = stop == 1;
    stop = stop == 2;
    if (!worker->levelStepWaiting) {
      MarkLevelCommit(worker, stop, TRANSFER_LEVEL_NONE);
      CommitQueuedStateTransitions(worker);
    }
    if (stop)
      break;
  }
  if (!stop && !worker->levelStepWaiting) {
    for (unsigned i = 0; i < 2; ++i) {
      /* The routine is read through a byte offset into the table; the
       * plain actions.list[i].run compiles differently. */
      unsigned off = i * sizeof(LevelIdleAction);
      if (worker->level == actions.list[i].level) {
        (worker->*(*(TransferStep *)((char *)&actions + off + 4)))();
        break;
      }
    }
  }
  UpdateStateBusyFlag(worker);
}
