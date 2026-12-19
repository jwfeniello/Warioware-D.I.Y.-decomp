/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UnregisterMpSender main_0201c6ac_usa_ReleaseChannelSlot
#define OS_DisableInterrupts target_02094b6c
#define OS_RestoreInterrupts target_02094b80
#define MpAssertFailed target_0201856c
#define RemoveOwnedChannelEntries target_0201b298
#define ClearMpSendRequest target_0201c3ac
#define SetMpHandleRegistered target_02018774
/* NAMES END */
#include "wwdiy/multiplayer.h"
extern "C" {
unsigned OS_DisableInterrupts();
void OS_RestoreInterrupts(unsigned), MpAssertFailed(int),
    RemoveOwnedChannelEntries(MpSRMgr *, MpSendHandle *, int),
    ClearMpSendRequest(MpSRMgr *, MpSendRequest *), SetMpHandleRegistered(MpSendHandle *, int);
}
/* Holds the interrupt state; the empty constructor and destructor keep
 * the frame layout of the retail code. */
struct ScopeTag { int state; ScopeTag() {} ~ScopeTag() {} };

/* Unregisters the sender in `slot`. Unless `keep` is set, a sender that
 * did not succeed gives up its remote ports (telling the peers) and its
 * sends in flight are forgotten. The handle goes back to IDLE (or DONE /
 * FAILED) and the slot is cleared. */
extern "C" void UnregisterMpSender(MpSRMgr *const manager, unsigned slot, int keep) {
  if (slot >= MP_MAX_HANDLES)
    MpAssertFailed(3928);
  if (manager->senders[slot]) {
    if (!keep && !manager->senders[slot]->base.succeeded)
      RemoveOwnedChannelEntries(manager, manager->senders[slot], 1);
    if (!keep) {
      ScopeTag scope;
      int i;
      unsigned irq = OS_DisableInterrupts();
      for (i = 0; i < MP_MAX_SEND_REQUESTS; ++i)
        if (manager->requests[i].sender == manager->senders[slot])
          ClearMpSendRequest(manager, &manager->requests[i]);
      OS_RestoreInterrupts(irq);
    }
    SetMpHandleRegistered(manager->senders[slot], 0);
    manager->senders[slot] = 0;
  }
}
