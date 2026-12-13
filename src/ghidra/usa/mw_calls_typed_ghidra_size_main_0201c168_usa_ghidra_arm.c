/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DropQueuedRecordsForAid main_0201c168_usa_ghidra
#define RemoveQueuedRecord target_0201bfc8
/* NAMES END */
#include "wwdiy/multiplayer.h"

extern void RemoveQueuedRecord();

/* Takes every queued record for `aid` out of the send queue, clearing its
 * resend interval first so it is not queued again. The scan restarts
 * after each removal because the queue shifts. */
void DropQueuedRecordsForAid(MpSRMgr *manager, int aid)
{
  MpRecord *record;
  unsigned i;
  int found;

  do {
    found = 0;
    for (i = 0; i < manager->queueCount; i = i + 1) {
      record = manager->queue[i];
      found = (unsigned)record->aid == aid;
      if (found) {
        record->interval = 0;
        RemoveQueuedRecord(manager, record);
        break;
      }
    }
    if (!found) {
      return;
    }
  } while (1);
}
