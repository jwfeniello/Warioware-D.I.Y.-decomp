/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateChildStates main_0201ace4_usa_UpdateChildStates
#define QueuePeerStateRecords target_0201bb20
#define CountActiveChannelSlots target_020199c0
/* NAMES END */
#include "wwdiy/multiplayer.h"
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

/* number of connected peers */
extern "C" u32 CountActiveChannelSlots(u8 *manager);
/* queues peer-state records about `aid` */
extern "C" void QueuePeerStateRecords(u8 *manager, int aid, int state);

/* Byte offsets of the fields of MpSRMgr.peers[0]. The fields are read by
 * byte address from the manager with a signed stride of 12
 * (sizeof(MpPeer)); manager->peers[i], or an unsigned sizeof stride,
 * compiles differently. */
#define PEER_CONNECTED 0x1520   /* MpPeer.connected */
#define PEER_VALUE 0x1522       /* MpPeer.value */
#define PEER_UPDATED 0x1528     /* MpPeer.updated */
#define PEER_CHANGED 0x1529     /* MpPeer.changed */
#define PEER_BYTE(i, field) (*(u8 *)(manager + (i) * 12 + (field)))
MP_CHECK(PEER_CONNECTED == (int)&((MpSRMgr *)0)->peers[0].connected);
MP_CHECK(PEER_CHANGED == (int)&((MpSRMgr *)0)->peers[0].changed);
MP_CHECK(sizeof(MpPeer) == 12);

#define CHANGE_CONNECTED 1
#define CHANGE_DISCONNECTED 2

/* Handles the peer updates since the last call: clears every peer's
 * updated and changed flags, noting which peers changed (connected with a
 * nonzero value, or disconnected). On the parent with at least two peers
 * connected it then queues peer-state records: for every connected child
 * if any peer newly connected, else for each child that disconnected. */
extern "C" void UpdateChildStates(u8 *manager) {
    u8 change[MP_MAX_PEERS];
    int any = 0;
    int anyConnected = 0;
    u32 i;
    for (i = 0; i < MP_MAX_PEERS; i++) {
        change[i] = 0;
        if (PEER_BYTE(i, PEER_UPDATED) == 0)
            continue;
        u8 connected = PEER_BYTE(i, PEER_CONNECTED);
        if (connected == 0 || *(u16 *)(manager + i * 12 + PEER_VALUE) != 0) {
            if (PEER_BYTE(i, PEER_CHANGED) != 0)
                change[i] = connected != 0 ? CHANGE_CONNECTED : CHANGE_DISCONNECTED;
        }
        PEER_BYTE(i, PEER_UPDATED) = 0;
        PEER_BYTE(i, PEER_CHANGED) = 0;
        any = 1;
        if (change[i] == CHANGE_CONNECTED)
            anyConnected = 1;
    }
    if (!any)
        return;
    int isParent = ((MpSRMgr *)manager)->myAid == MP_PARENT_AID ? 1 : 0;
    if (!isParent)
        return;
    if (CountActiveChannelSlots(manager) < 2)
        return;
    u8 aid;
    if (anyConnected) {
        for (aid = 1; aid < MP_MAX_PEERS; aid++) {
            u8 connected = PEER_BYTE(aid, PEER_CONNECTED);
            if (connected != 0)
                QueuePeerStateRecords(manager, aid, connected);
        }
    } else {
        for (aid = 1; aid < MP_MAX_PEERS; aid++) {
            if (change[aid] != 0) {
                u8 connected = PEER_BYTE(aid, PEER_CONNECTED);
                if (connected == 0)
                    QueuePeerStateRecords(manager, aid, connected);
            }
        }
    }
}
