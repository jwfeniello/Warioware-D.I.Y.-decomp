/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetChannelSlots main_0201a040_usa_ResetChannelSlots
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
#define ResetPacketRing target_0201a9e8
#define ResetChannelSlotArray target_0201aef4
#define UnregisterMpSender target_0201c6ac
#define ClearAllChannelEntries target_0201c3c8
#define SetMpHandleRegistered target_02018774
#define InitChannelRecords target_0201b32c
/* NAMES END */
#include "wwdiy/multiplayer.h"
extern "C" {
unsigned DisableIrq();
void SetIrqDisableBit(unsigned);
void ResetPacketRing(MpSRMgr *);
void ResetChannelSlotArray(MpSRMgr *);
void UnregisterMpSender(MpSRMgr *, unsigned index, int);
void ClearAllChannelEntries(MpSRMgr *);
void SetMpHandleRegistered(MpRecvHandle *, int registered);
void InitChannelRecords(MpSRMgr *);
}

/* Returns the manager to the unconnected state with interrupts disabled:
 * no local AID, an empty packet ring and remote port list, every sender
 * list entry released, every listed receiver unregistered and removed,
 * the receiver tags restarted at 1 and the record queue and record
 * handles reset. */
extern "C" void ResetChannelSlots(MpSRMgr *manager) {
  volatile unsigned irq = DisableIrq();
  manager->myAid = MP_NO_AID;
  ResetPacketRing(manager);
  ResetChannelSlotArray(manager);
  for (unsigned i = 0; i < MP_MAX_HANDLES; ++i)
    UnregisterMpSender(manager, i, 1);
  manager->field1630 = 0;
  ClearAllChannelEntries(manager);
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
  SetIrqDisableBit(irq);
}
