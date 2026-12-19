/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConnectToChosenParent main_0201e050_usa_SelectMatchingChannelPeer
#define QueueMpStates target_0201e300
#define OS_DisableInterrupts target_02094b6c
#define OS_RestoreInterrupts target_02094b80
#define MpAssertFailed target_0201856c
#define RaiseMpError target_0201ef74
#define memcmp target_020a8d1c
/* NAMES END */
#include "wwdiy/multiplayer.h"
extern "C" {
unsigned OS_DisableInterrupts();
void OS_RestoreInterrupts(unsigned);
void MpAssertFailed(int), RaiseMpError(MpMgr *, int);
int QueueMpStates(MpMgr *, int),
    memcmp(const void *, const void *, unsigned);
}
/* Disables interrupts for its lifetime. */
struct InterruptGuard {
  unsigned prior;
  InterruptGuard() : prior(OS_DisableInterrupts()) {}
  ~InterruptGuard() { OS_RestoreInterrupts(prior); }
};

/* Connects to the chosen parent while scanning: the parent must still be
 * among the found parents (same BSSID and TGID), else the session gets
 * MP_ERROR_PARENT_LOST and 0 is returned. On success the reconnect state
 * is cleared and the steps to IDLE and on to MP_STATE_CHILD_MP are
 * queued; returns 1. A chosen parent must be set (assertion). */
extern "C" int ConnectToChosenParent(MpMgr *session) {
  if (!session->chosenParent.timer)
    MpAssertFailed(0x16e1);
  if (session->state == MP_STATE_SCANNING && session->chosenParent.timer) {
    {
      InterruptGuard irq;
      MpFoundParent *chosen = &session->chosenParent;
      int found;
      int i;
      MpFoundParent *parent;
      int count;
      found = 0;
      count = session->foundParentSlots;
      for (i = 0; i < count; ++i) {
        parent = &session->foundParents[i];
        if (parent->timer &&
            !memcmp(parent->bssid, chosen->bssid, 6) &&
            parent->tgid == chosen->tgid) {
          found = 1;
          break;
        }
      }
      if (!found) {
        RaiseMpError(session, MP_ERROR_PARENT_LOST);
        return 0;
      }
    }
    session->reconnecting = 0;
    session->reconnectRequested = 0;
    session->field1C92 = 0;
    QueueMpStates(session, MP_STATE_IDLE);
    QueueMpStates(session, MP_STATE_CHILD_MP);
    return 1;
  }
  return 0;
}
