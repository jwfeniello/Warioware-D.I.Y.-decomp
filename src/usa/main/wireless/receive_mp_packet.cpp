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

#define MP_WINDOW_PACKETS 0x100
#define PARENT_HEADER_SIZE 4 /* a parent's packets also carry the mask of AIDs they are for */
#define CHILD_HEADER_SIZE 2

/* The receivers' vtable: slot 4 takes one packet (data, size, number in the
 * window). */
struct PacketReceiver {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void receivePacket(u8 *data, int size, int packet);
};
#define RECEIVE_PACKET(receiver, data, size, packet) \
    ((PacketReceiver *)(receiver))->receivePacket(data, size, packet)

/* Takes one packet that arrived from system `aid`. The header says which
 * port it is for, its number in the window and (from a parent) which AIDs
 * it is for. On a record port it goes to the manager's receiver for that
 * system; a complete record is carried out and the receiver made ready for
 * the next. On a user port it goes to the claimed receiver for that system
 * and port, which leaves the list when its transfer is complete. A full
 * window is confirmed with an MP_RECORD_9. */
static const int sNone = 0;
static inline int Value(const int &value) { return value; }
static inline int Zero(int x) { return x * 0; }
static inline int Diff(int a, int b) { return a - b; }
extern "C" void ReceiveMpPacket(MpSRMgr *manager, int aid, u8 *packet, int length)
{
    u8 *data;
    MpMgr *session = gMpMgr;
    int fromParent = aid == MP_PARENT_AID;
    int total = fromParent ? GetMpParentPacketSize(manager) : GetMpChildPacketSize(manager);
    int hasPeerData = session->perPeerSize != 0;
    int headerSize = fromParent ? PARENT_HEADER_SIZE : CHILD_HEADER_SIZE;
    /* Always 0, but retail chooses between two values that both come to 0:
     * the test of hasPeerData is still in its code. */
    const int none = 0;
    int peerHeaderSize = hasPeerData ? headerSize * 0 : none;
    int peerBlocks = fromParent ? session->field24 + 1 : 1;
    int extraSize = session->perPeerSize * peerBlocks;
    int size = total - (extraSize + (headerSize + peerHeaderSize));
    u8 *body = packet + headerSize;
    data = body + peerHeaderSize;
    if (total != length) MpAssertFailed(0x1162);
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
    switch (port) {
    case MP_PORT_RECORDS:
    case MP_PORT_RECORDS_8_TO_10: {
        int onPort14 = port == MP_PORT_RECORDS_8_TO_10;
        MpSysRecvHandle *records;
        if (onPort14)
            records = manager->recordReceivers14 + aid;
        else
            records = manager->recordReceivers + aid;
        MpRecvHandle *receiver = &records->recv;
        receiver->base.packetSize = size;
        receiver->base.windowSize = MP_WINDOW_PACKETS;
        RECEIVE_PACKET(receiver, data + extraSize, size, number);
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
    }
    if ((u32)port > MP_MAX_USER_PORT) return;
    if (manager->field1515 == 0) return;
    MpRecvHandle *receiver = 0;
    for (u32 i = 0; i < MP_MAX_HANDLES; i++) {
        receiver = manager->receivers[i];
        if (receiver != 0 && aid == receiver->aid && port == receiver->port) break;
        receiver = 0;
    }
    if (receiver == 0 || receiver->claimed == 0) return;
    receiver->base.packetSize = size;
    receiver->base.windowSize = MP_WINDOW_PACKETS;
    RECEIVE_PACKET(receiver, data + extraSize, size, number);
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
