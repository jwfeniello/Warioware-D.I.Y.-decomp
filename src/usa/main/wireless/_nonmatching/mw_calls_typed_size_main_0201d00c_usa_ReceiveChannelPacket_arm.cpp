/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReceiveMpPacket main_0201d00c_usa_ReceiveChannelPacket
#define QueueMpWindowDoneRecord target_0201bde8
#define MpAssertFailed target_0201856c
#define GetPacketType target_0201d344
#define GetMpPacketNumber target_0201d360
#define GetMpPacketPort target_0201d380
#define GetMpBytesLeft target_02018be8
#define AdvanceMpRecvWindow target_0201ce00
#define GetMpParentPacketSize target_0201d3ec
#define GetMpChildPacketSize target_0201d454
#define HandleMpRecord target_0201c1dc
#define ResetMpHandle target_020186dc
#define CloseChannelSlotsForOwner target_02019e10
#define gMpMgr target_021a2b34
/* NAMES END */
#include "wwdiy/multiplayer_calls.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern "C" int GetMpParentPacketSize(MpSRMgr *);
extern "C" int GetMpChildPacketSize(MpSRMgr *);
extern "C" void GetPacketType(const u8 *packet, int reverseBytes);
extern "C" int GetMpPacketNumber(const u8 *packet, int reverseBytes);
extern "C" int GetMpPacketPort(const u8 *packet, int reverseBytes);
extern "C" int GetMpBytesLeft(MpRecvHandle *);
extern "C" void HandleMpRecord(MpSRMgr *, u8 *record, int aid);
extern "C" void QueueMpWindowDoneRecord(MpSRMgr *, MpRecvHandle *);
extern "C" void AdvanceMpRecvWindow(MpSRMgr *, MpRecvHandle *, int window);
extern "C" void ResetMpHandle(MpRecvHandle *);
extern "C" void CloseChannelSlotsForOwner(MpSRMgr *, MpRecvHandle *);

/* MpAssertFailed with more arguments than it takes: what the registers hold
 * at that place. */
#define CheckFailedWith ((void (*)(int, ...))MpAssertFailed)
#define MP_WINDOW_PACKETS 0x100
/* The receivers' slot 4: take one packet (data, size, number in the
 * window). */
typedef void (*ReceivePacket)(MpRecvHandle *receiver, u8 *data, int size, int packet);
#define RECEIVE(receiver) ((ReceivePacket)(receiver)->base.vtable->hasDataToSend)

/* Takes one packet that arrived from system `aid`. The header says which
 * port it is for, its number in the window and (from a parent) which AIDs
 * it is for. On a record port it goes to the manager's receiver for that
 * system; a complete record is carried out and the receiver made ready for
 * the next. On a user port it goes to the claimed receiver for that system
 * and port, which leaves the list when its transfer is complete. A full
 * window is confirmed with an MP_RECORD_9. */
extern "C" void ReceiveMpPacket(MpSRMgr *manager, int aid, u8 *packet, int length)
{
    MpMgr *session = gMpMgr;
    int fromParent = aid == MP_PARENT_AID;
    int total = fromParent ? GetMpParentPacketSize(manager) : GetMpChildPacketSize(manager);
    int headerSize = fromParent ? 4 : 2;
    int peerBlocks = fromParent ? session->field24 + 1 : 1;
    int extraSize = session->perPeerSize * peerBlocks;
    int size = total - (extraSize + headerSize);
    u8 *body = packet + headerSize;
    if (total != length) CheckFailedWith(0x1162, body, 0, extraSize + headerSize);
    u32 destMask;
    int number, port;
    if (fromParent) {
        GetPacketType(packet, 0);
        number = GetMpPacketNumber(packet, 0);
        destMask = *(u16 *)(packet + 2);
        port = GetMpPacketPort(packet, 0);
    } else {
        GetPacketType(packet, 0);
        number = GetMpPacketNumber(packet, 0);
        destMask = 1 << MP_PARENT_AID;
        port = GetMpPacketPort(packet, 0);
    }
    if (!(destMask & (1 << manager->myAid))) return;
    if (port == MP_PORT_RECORDS || port == MP_PORT_RECORDS_8_TO_10) {
        int onPort14 = port == MP_PORT_RECORDS_8_TO_10;
        MpSysRecvHandle *records =
            (onPort14 ? manager->recordReceivers14 : manager->recordReceivers) + aid;
        MpRecvHandle *receiver = &records->recv;
        receiver->base.packetSize = size;
        receiver->base.windowSize = MP_WINDOW_PACKETS;
        RECEIVE(receiver)(receiver, body + extraSize, size, number);
        if (receiver->base.progress != 0 && !GetMpBytesLeft(receiver)) {
            HandleMpRecord(manager, records->data, aid);
            if (!onPort14) QueueMpWindowDoneRecord(manager, receiver);
            AdvanceMpRecvWindow(manager, receiver, receiver->base.window);
            if (receiver->base.finished == 0) MpAssertFailed(0x11c2);
            receiver->base.succeeded = 1;
            ResetMpHandle(receiver);
            return;
        }
        if (receiver->base.packetIndex < receiver->base.windowSize) return;
        if (onPort14) MpAssertFailed(0x11d1);
        QueueMpWindowDoneRecord(manager, receiver);
        return;
    }
    if ((u32)port > MP_MAX_USER_PORT) return;
    if (manager->field1515 == 0) return;
    MpRecvHandle *receiver = 0;
    for (u32 i = 0; i < MP_MAX_HANDLES; i++) {
        MpRecvHandle *candidate = manager->receivers[i];
        if (candidate != 0 && aid == candidate->aid && port == candidate->port) {
            receiver = candidate;
            break;
        }
    }
    if (receiver == 0 || receiver->claimed == 0) return;
    receiver->base.packetSize = size;
    receiver->base.windowSize = MP_WINDOW_PACKETS;
    RECEIVE(receiver)(receiver, body + extraSize, size, number);
    if (receiver->base.progress != 0 && !GetMpBytesLeft(receiver)) {
        QueueMpWindowDoneRecord(manager, receiver);
        AdvanceMpRecvWindow(manager, receiver, receiver->base.window);
        if (receiver->base.finished == 0) MpAssertFailed(0x1206);
        receiver->base.succeeded = 1;
        CloseChannelSlotsForOwner(manager, receiver);
        return;
    }
    if (receiver->base.packetIndex >= receiver->base.windowSize)
        QueueMpWindowDoneRecord(manager, receiver);
}
