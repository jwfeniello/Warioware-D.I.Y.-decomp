/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetHeadEventGroup main_02023c64_usa_GetMappedState
#define TransferAssertFailed target_02020b8c
#define gTransferEventGroups target_020b7a0c
/* NAMES END */
#include "wwdiy/transfer_worker.h"

#define EVENT_CODE_COUNT 12
/* 0x020b7a0c: the group of each kind-1 event code 1-12:
 * 0 1 1 0 0 1 1 2 0 1 2 0. */
struct EventCodeGroups {
  int values[EVENT_CODE_COUNT];
};
extern "C" {
extern EventCodeGroups gTransferEventGroups;
void TransferAssertFailed(int);
}

/* The group (0-2) of the event at the head of the event queue: kind 1 by
 * its code through the table, kind 2 is group 2, kind 3 group 0. Stops
 * (TransferAssertFailed does not return) on a bad code or kind, including an
 * empty queue. */
extern "C" int GetHeadEventGroup(TransferWorker *worker) {
  switch (worker->eventKind[0]) {
  case 1: {
    EventCodeGroups table = gTransferEventGroups;
    int i = worker->eventValue[0] - 1;
    if (i < 0 || (unsigned)i >= EVENT_CODE_COUNT)
      TransferAssertFailed(4739);
    return table.values[i];
  }
  case 2:
    return 2;
  case 3:
    return 0;
  default:
    TransferAssertFailed(4753);
    return 0;
  }
}
