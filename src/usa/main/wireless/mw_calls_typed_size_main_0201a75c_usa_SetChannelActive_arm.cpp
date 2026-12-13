/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetChannelActive main_0201a75c_usa_SetChannelActive
#define SetMpPeer target_0201ae58
#define ResetMpHandle target_020186dc
#define ClearChannelRecordsForBoth target_0201ba70
#define QueuePeerStateRecords target_0201bb20
#define MarkChannelEntries target_0201b098
#define DropQueuedRecordsForAid target_0201c168
#define MarkChannelActiveBits target_0201cfc8
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
/* NAMES END */
#include "wwdiy/multiplayer.h"
extern "C" {
/* sets peer `aid`: connected, value, data */
void SetMpPeer(MpSRMgr *, int aid, int connected, int value, int data),
    ClearChannelRecordsForBoth(MpSRMgr *, unsigned char aid),
    /* queues peer-state records about `aid` */
    QueuePeerStateRecords(MpSRMgr *, int aid, int state),
    MarkChannelEntries(MpSRMgr *, int aid),
    DropQueuedRecordsForAid(MpSRMgr *, int aid), ResetMpHandle(MpSysRecvHandle *),
    MarkChannelActiveBits(MpSRMgr *, int aid);
unsigned DisableIrq();
void SetIrqDisableBit(unsigned);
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
      ClearChannelRecordsForBoth(manager, aid);
      QueuePeerStateRecords(manager, MP_PARENT_AID, 1);
    } else {
      MarkChannelEntries(manager, aid);
      volatile unsigned irq = DisableIrq();
      DropQueuedRecordsForAid(manager, aid);
      ResetMpHandle(&manager->recordReceivers[aid]);
      ResetMpHandle(&manager->recordReceivers14[aid]);
      manager->peerBits &= ~(1 << aid);
      SetIrqDisableBit(irq);
      MarkChannelActiveBits(manager, aid);
      SetMpPeer(manager, aid, 0, 0, 0);
    }
  }
}
