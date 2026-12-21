#include "wwdiy/multiplayer.h"
extern "C" {
unsigned OS_DisableInterrupts();
void OS_RestoreInterrupts(unsigned);
void ResetPacketRing(MpSRMgr *);
void ClearMpRemotePorts(MpSRMgr *);
void UnregisterMpSender(MpSRMgr *, unsigned index, int);
void ClearMpSendRequests(MpSRMgr *);
void SetMpHandleRegistered(MpRecvHandle *, int registered);
void InitChannelRecords(MpSRMgr *);
}

/* Returns the manager to the unconnected state with interrupts disabled:
 * no local AID, an empty packet ring and remote port list, every sender
 * list entry released, every listed receiver unregistered and removed,
 * the receiver tags restarted at 1 and the record queue and record
 * handles reset. */
extern "C" void ResetChannelSlots(MpSRMgr *manager) {
  volatile unsigned irq = OS_DisableInterrupts();
  manager->myAid = MP_NO_AID;
  ResetPacketRing(manager);
  ClearMpRemotePorts(manager);
  for (unsigned i = 0; i < MP_MAX_HANDLES; ++i)
    UnregisterMpSender(manager, i, 1);
  manager->field1630 = 0;
  ClearMpSendRequests(manager);
  for (int i = 0; i < MP_MAX_HANDLES; ++i) {
    /* &manager->receivers[i], computed from the byte address: the
     * indexed form compiles differently */
    MpRecvHandle **receiver =
        (MpRecvHandle **)((unsigned char *)manager + i * 4 + 0x16d4);
    if (*receiver) {
      SetMpHandleRegistered(*receiver, 0);
      *receiver = 0;
    }
  }
  manager->nextTag = 1;
  InitChannelRecords(manager);
  OS_RestoreInterrupts(irq);
}
