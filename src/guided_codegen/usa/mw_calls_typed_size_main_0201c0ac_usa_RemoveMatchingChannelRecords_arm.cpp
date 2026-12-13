/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CancelWindowRecords main_0201c0ac_usa_RemoveMatchingChannelRecords
#define RemoveQueuedRecord target_0201bfc8
/* NAMES END */
#include "wwdiy/multiplayer.h"
extern "C" {
void RemoveQueuedRecord(MpSRMgr *, MpRecord *);
}

/* Handles an MP_RECORD_10 (the sender's answer to a window record): every
 * queued MP_RECORD_9 for the same AID, tag, window and port loses its
 * resend interval and is taken out of the queue. */
extern "C" void
CancelWindowRecords(MpSRMgr *manager, unsigned aid, unsigned tag,
                             unsigned window, unsigned port) {
  for (unsigned i = 0; i < manager->queueCount; ++i) {
    MpRecord *record = manager->queue[i];
    if (record->kind == MP_RECORD_9) {
      bool match = record->aid == (unsigned char)aid;
      if (match)
        match = record->u.window.tag == tag;
      if (match)
        match = record->u.window.window == window;
      if (match)
        match = record->u.window.port == port;
      if (match) {
        record->interval = 0;
        RemoveQueuedRecord(manager, record);
      }
    }
  }
}
