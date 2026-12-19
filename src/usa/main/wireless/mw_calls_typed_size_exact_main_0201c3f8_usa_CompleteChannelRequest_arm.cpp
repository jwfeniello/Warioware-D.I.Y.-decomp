/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CompleteMpSendRequest main_0201c3f8_usa_CompleteChannelRequest
#define MpAssertFailed target_0201856c
#define OS_DisableInterrupts target_02094b6c
#define OS_RestoreInterrupts target_02094b80
/* NAMES END */
#include "wwdiy/multiplayer.h"
extern "C" {
unsigned OS_DisableInterrupts();
void OS_RestoreInterrupts(unsigned), MpAssertFailed(int);
}

// Empty scope object with a user-declared constructor and destructor; it
// owns no data but still reserves the 4-byte frame slot seen in retail.
struct ScopeTag {
  ScopeTag() {}
  ~ScopeTag() {}
};

/* Called from the WM send callback with the request id it was given:
 * one send fewer is in flight, and the request with that id is marked
 * done, failed when `failed` is set. Interrupts are off meanwhile. */
extern "C" void
CompleteMpSendRequest(MpSRMgr *manager, unsigned id, int failed) {
  MpSendRequest *found;
  ScopeTag scope;
  unsigned irq = OS_DisableInterrupts();
  found = 0;
  if (!manager->field1630)
    MpAssertFailed(3769);
  if (manager->field1630)
    --manager->field1630;
  for (unsigned i = 0; i < MP_MAX_SEND_REQUESTS; ++i) {
    if (manager->requests[i].sender && id == manager->requests[i].id) {
      found = &manager->requests[i];
      break;
    }
  }
  if (found) {
    if (found->done)
      MpAssertFailed(3787);
    found->done = 1;
    found->failed = failed;
  }
  OS_RestoreInterrupts(irq);
}
