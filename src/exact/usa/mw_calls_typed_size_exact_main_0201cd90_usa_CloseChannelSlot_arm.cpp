/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UnregisterMpReceiver main_0201cd90_usa_CloseChannelSlot
#define MpAssertFailed target_0201856c
#define QueueCloseChannelRecord target_0201bc50
#define SetMpHandleRegistered target_02018774
/* NAMES END */
#include "wwdiy/multiplayer.h"
typedef unsigned int u32;
extern "C" void MpAssertFailed(int);
extern "C" void QueueCloseChannelRecord(MpSRMgr *, MpRecvHandle *);
extern "C" void SetMpHandleRegistered(MpRecvHandle *, int);

/* Unregisters the receiver in `slot`. One that did not succeed tells its
 * peer with an MP_RECORD_CLOSE; the handle goes back to IDLE (or DONE /
 * FAILED) and the slot is cleared. */
extern "C" void UnregisterMpReceiver(MpSRMgr *manager, u32 slot)
{
    if (slot >= MP_MAX_HANDLES) MpAssertFailed(0x10ba);
    MpRecvHandle *receiver = manager->receivers[slot];
    if (receiver == 0) return;
    if (receiver->base.succeeded == 0) QueueCloseChannelRecord(manager, receiver);
    SetMpHandleRegistered(manager->receivers[slot], 0);
    manager->receivers[slot] = 0;
}
