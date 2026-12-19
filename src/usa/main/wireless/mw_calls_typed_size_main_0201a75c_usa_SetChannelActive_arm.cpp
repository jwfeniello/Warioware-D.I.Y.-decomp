/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetChannelActive main_0201a75c_usa_SetChannelActive
#define SetMpPeer target_0201ae58
#define ResetMpHandle target_020186dc
#define QueueMpGreetingRecords target_0201ba70
#define QueuePeerStateRecords target_0201bb20
#define MarkChannelEntries target_0201b098
#define DropQueuedRecordsForAid target_0201c168
#define MarkMpReceiversDone target_0201cfc8
#define OS_DisableInterrupts target_02094b6c
#define OS_RestoreInterrupts target_02094b80
/* NAMES END */
#include "wwdiy/multiplayer.h"
extern "C" {
/* sets peer `aid`: connected, value, data */
void SetMpPeer(MpSRMgr *, int aid, int connected, int value, int data),
    QueueMpGreetingRecords(MpSRMgr *, unsigned char aid),
    /* queues peer-state records about `aid` */
    QueuePeerStateRecords(MpSRMgr *, int aid, int state),
    MarkChannelEntries(MpSRMgr *, int aid),
    DropQueuedRecordsForAid(MpSRMgr *, int aid), ResetMpHandle(MpSysRecvHandle *),
    MarkMpReceiversDone(MpSRMgr *, int aid);
unsigned OS_DisableInterrupts();
void OS_RestoreInterrupts(unsigned);
}

/* On the parent, records that child `aid` connected or disconnected. A
 * connection marks the peer connected, queues two kind-1 records to it
 * (bytes[0] 0 and 1) and queues the parent's peer state (state 1). A
 * disconnection marks the peer's remote ports for removal and, with
 * interrupts disabled, drops its entries, resets its two record receivers
 * and clears its peerBits bit; then marks every listed receiver of that
 * AID done and the peer not connected. */
extern "C" void SetChannelActive(MpSRMgr *manager, int aid, int connected) {
  int isParent = manager->myAid == MP_PARENT_AID;
  if (isParent && aid) {
    if (connected) {
      SetMpPeer(manager, aid, 1, 0, 0);
      QueueMpGreetingRecords(manager, aid);
      QueuePeerStateRecords(manager, MP_PARENT_AID, 1);
    } else {
      MarkChannelEntries(manager, aid);
      volatile unsigned irq = OS_DisableInterrupts();
      DropQueuedRecordsForAid(manager, aid);
      ResetMpHandle(&manager->recordReceivers[aid]);
      ResetMpHandle(&manager->recordReceivers14[aid]);
      manager->peerBits &= ~(1 << aid);
      OS_RestoreInterrupts(irq);
      MarkMpReceiversDone(manager, aid);
      SetMpPeer(manager, aid, 0, 0, 0);
    }
  }
}
