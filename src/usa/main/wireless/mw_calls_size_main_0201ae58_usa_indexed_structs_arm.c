/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetMpPeer main_0201ae58_usa_indexed_structs
#define MemCopyAsm target_020956d8
/* NAMES END */
#include "wwdiy/multiplayer.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;

 MemCopyAsm();

/* Byte offsets of the fields of MpSRMgr.peers[0]. The retail code
 * addresses them from the manager and the peer's byte offset; the
 * manager->peers[aid] form compiles differently. */
#define PEER_CONNECTED 0x1520   /* MpPeer.connected */
#define PEER_VALUE 0x1522       /* MpPeer.value */
#define PEER_DATA 0x1524        /* MpPeer.data */
#define PEER_UPDATED 0x1528     /* MpPeer.updated */
#define PEER_CHANGED 0x1529     /* MpPeer.changed */
#define AT(base, type, offset) (*(type *)((u8 *)(base) + (offset)))
MP_CHECK(PEER_DATA == (int)&((MpSRMgr *)0)->peers[0].data);
MP_CHECK(PEER_CHANGED == (int)&((MpSRMgr *)0)->peers[0].changed);

/* Updates what the manager knows about peer `aid`: connected flag and
 * value, with `changed` set when either differs from before and `updated`
 * set always. When `data` is given and peers carry data, copies
 * peerDataSize bytes of it to the peer's data (the value is passed as a
 * stray fourth argument). */
void SetMpPeer(u8 *manager, u32 aid, u8 connected, u16 value, s32 data) {
    u8 *connectedFlags;
    s32 offset;
    s8 changed;
    u32 size;
    void *peer;

    if (aid >= MP_MAX_PEERS) {
        return;
    }
    offset = aid * sizeof(MpPeer);
    connectedFlags = manager + PEER_CONNECTED;
    changed = 1;
    if ((connected == *(connectedFlags + offset)) && (value == AT(manager + offset, u16, PEER_VALUE))) {
        changed = 0;
    }
    peer = manager + offset;
    AT(peer, s8, PEER_CHANGED) = changed;
    *(connectedFlags + offset) = connected;
    AT(peer, u16, PEER_VALUE) = value;
    AT(peer, s8, PEER_UPDATED) = 1;
    size = ((MpSRMgr *)manager)->peerDataSize;
    if ((size != 0) && (data != 0)) {
        MemCopyAsm(data, AT(peer, u32, PEER_DATA), size, value);
    }
}
