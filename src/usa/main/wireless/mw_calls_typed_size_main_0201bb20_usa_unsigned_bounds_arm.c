/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QueuePeerStateRecords main_0201bb20_usa_unsigned_bounds
#define EnqueueChannelRecord target_0201b9c4
#define GetMpPeerValue target_0201a64c
#define GetActiveChannelMask_0201996c target_0201996c
#define ClearChannelRecord target_0201b554
/* NAMES END */
#include "wwdiy/multiplayer.h"
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern s32 EnqueueChannelRecord();
/* MpPeer.value of `aid`, 0 if not connected */
s16 GetMpPeerValue();
s32 GetActiveChannelMask_0201996c();
void ClearChannelRecord();

/* Queues a peer-state record about `aid` (its state and its peer value):
 * on the parent to every connected AID, on a child to the parent. */
void QueuePeerStateRecords(MpSRMgr *manager, u8 aid, s8 state) {
    MpRecord record;

    s32 isParent;
    s32 destinations;
    u8 to;

    ClearChannelRecord(manager, &record);
    record.kind = MP_RECORD_PEER_STATE;
    record.u.peer.aid = aid;
    record.u.peer.state = state;
    record.u.peer.value = GetMpPeerValue(manager, aid);
    if (manager->myAid == MP_PARENT_AID) {
        isParent = 1;
    } else {
        isParent = 0;
    }
    if (isParent <= 0U) {
        destinations = 1 << MP_PARENT_AID;
    } else {
        destinations = GetActiveChannelMask_0201996c(manager, 0);
    }
    to = 0;
    do {
        if (destinations & (1 << to)) {
            record.aid = to;
            EnqueueChannelRecord(manager, &record);
        }
        to += 1;
    } while ((u32) to < MP_MAX_PEERS);
}
