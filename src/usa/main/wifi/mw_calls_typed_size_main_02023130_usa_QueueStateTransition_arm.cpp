/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QueueStateTransition main_02023130_usa_QueueStateTransition
#define AppendQueuedLevel target_0202340c
#define gTransferLevelPaths target_020b7a7c
#define GetLastConnectionState target_0202324c
#define LookupLevelMoveStart target_02023050
#define UpdateStateBusyFlag target_020262cc
/* NAMES END */
#include "wwdiy/transfer_worker.h"

typedef int (TransferWorker::*TransferStep)();
#define LEVEL_PATH_COUNT 3
#define LEVEL_PATH_STEPS 15

/* The levels to pass through between two levels that are not neighbours,
 * ended by TRANSFER_LEVEL_NONE. */
struct LevelPath {
  int from, to, steps[LEVEL_PATH_STEPS];
};
/* 0x020b7a7c: 0->2 through 1, 2->0 through 1, and an unused 3->3 row. */
struct LevelPaths {
  LevelPath rows[LEVEL_PATH_COUNT];
};
extern "C" {
extern LevelPaths gTransferLevelPaths;
int GetLastConnectionState(TransferWorker *);
TransferStep LookupLevelMoveStart(TransferWorker *, int, int);
void AppendQueuedLevel(TransferWorker *, int), UpdateStateBusyFlag(TransferWorker *);
}

/* Queues a move from the last queued level to `target`: through the
 * levels of its path when it has one, or directly when the two are
 * neighbours. Returns 0 when no such move exists. */
extern "C" int QueueStateTransition(TransferWorker *worker, int target) {
  LevelPaths paths = gTransferLevelPaths;
  int current = GetLastConnectionState(worker);
  int found = 0;
  for (unsigned i = 0; i < LEVEL_PATH_COUNT; ++i) {
    LevelPath *path = &paths.rows[i];
    if (current == path->from && target == path->to) {
      for (int j = 0; j < LEVEL_PATH_STEPS; ++j) {
        if (path->steps[j] == TRANSFER_LEVEL_NONE)
          break;
        AppendQueuedLevel(worker, path->steps[j]);
      }
      AppendQueuedLevel(worker, paths.rows[i].to);
      found = 1;
      break;
    }
  }
  if (!found) {
    if (LookupLevelMoveStart(worker, current, target)) {
      AppendQueuedLevel(worker, target);
      found = 1;
    }
  }
  if (!found)
    return 0;
  UpdateStateBusyFlag(worker);
  return 1;
}
