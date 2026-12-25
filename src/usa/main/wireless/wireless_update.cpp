#include "wwdiy/multiplayer_calls.h"
typedef unsigned long u32;
typedef unsigned short u16;
typedef unsigned char u8;

extern "C" {
extern MpMgr *gMpMgr;
/* 020c090c: the header of an empty packet (packet number 0, port 15: no
 * handle; from a parent also "for no AID"), then the limits. */
extern const u16 gMpNoDestination, gMpEmptyChildNumber, gMpEmptyParentNumber, gMpEmptyChildPort, gMpEmptyParentPort;
extern int gMpPacketConstants[], gMpMinPacketsPerFrame;   /* [7] and the other: 1 */

void DrainReceivedPackets(MpSRMgr *manager);
int GetMpPeerValue(MpSRMgr *manager, int aid);
void QueuePeerStateRecords(MpSRMgr *manager, int aid, int connected);
void RemoveMarkedChannelEntries(MpSRMgr *manager);
void UpdateMpReceivers(MpSRMgr *manager);
void QueueMpSessionOverRecords(MpSRMgr *manager, u32 aidMask);
void CountDownMpRecordDelays(MpSRMgr *manager);
void UpdateChildStates(MpSRMgr *manager);
int HasMpSendsInFlight(MpSRMgr *manager);
void ProcessSendResults(MpSRMgr *manager);
int IsWirelessPeerIdle(MpSRMgr *manager);
void ServiceSendQueue(MpSRMgr *manager, MpSysSendHandle *sender);
u32 GetMpParentPacketSize(MpSRMgr *manager);
u32 GetMpChildPacketSize(MpSRMgr *manager);
MpSendHandle *SelectMpSender(MpSRMgr *manager);
void SetMpPacketPort(const u16 &port, u8 *packet, int reverseBytes);
void SetMpPacketNumber(const u16 &number, u8 *packet, int reverseBytes);
void SetMpPacketDestMask(const u16 &aidMask, u8 *packet, int reverseBytes);
u16 GetMpDestMask(MpSRMgr *manager, u32 destMask, u32 doneMask);
int GetMpPeerMask(MpSRMgr *manager, int includeSelf);
void CompleteMpSendRequest(MpSRMgr *manager, u32 id, int failed);
int WM_SetMPDataToPortEx(void *callback, u32 argument, u8 *data, u16 size, int destMask, int port, int priority);
void Wireless_OnPortSend(void);
}

/* What the header grows by when each system has room for data of its own in
 * the packet (MpMgr.perPeerSize): nothing. */
static const u32 PEER_DATA_HEADER_SIZE = 0;

#define MP_WM_PORT 12
#define MP_WM_PRIORITY 2

#pragma always_inline on
static inline int IsParent(const MpSRMgr *manager) { return manager->myAid == MP_PARENT_AID; }

/* std::max(session->maxPlayers, 1); the maximum picks a pointer, as matched. */
static inline int GetPacketsPerFrame(const MpMgr *session) {
    int players = session->maxPlayers;
    return *(players < gMpPacketConstants[7] ? &gMpMinPacketsPerFrame : &players);
}

/* One frame of the send/receive manager: takes the packets that arrived,
 * tells the parent when this child is ready, looks after the receivers and
 * the records, and, once the last packets are confirmed, sends the next. A
 * packet has a header (port and number; from a parent also the AIDs it is
 * for), room for perPeerSize bytes of each system, and the data of the
 * sender chosen by SelectMpSender. With nothing to send, one empty packet
 * is prepared but not sent.
 *
 * The order of the first declarations decides the stack slots. */
extern "C" void WirelessUpdate(MpSRMgr *manager) {
    u32 peerSize;
    int stop;
    MpSendHandle *sender;
    u32 slot;
    u32 irq;
    unsigned room;
    MpMgr *session = gMpMgr;
    DrainReceivedPackets(manager);
    if (!manager->field1515 && manager->myAid != MP_NO_AID) {
        if (IsParent(manager)) {
            manager->field1515 = 1;
        } else {
            InterruptLock lock;
            u32 oldIrq = OS_DisableInterrupts();
            if (manager->field1514 >= 2 && GetMpPeerValue(manager, MP_PARENT_AID)) {
                manager->field1515 = 1;
                QueuePeerStateRecords(manager, manager->myAid, 1);
            }
            OS_RestoreInterrupts(oldIrq);
        }
    }
    RemoveMarkedChannelEntries(manager);
    UpdateMpReceivers(manager);
    if (manager->peerBits) {
        QueueMpSessionOverRecords(manager, manager->peerBits);
        manager->peerBits = 0;
    }
    CountDownMpRecordDelays(manager);
    UpdateChildStates(manager);
    if (HasMpSendsInFlight(manager))
        return;
    ProcessSendResults(manager);
    if (!IsWirelessPeerIdle(manager))
        return;
    ServiceSendQueue(manager, &manager->recordSender);
    ServiceSendQueue(manager, &manager->recordSender14);

    bool isParent = IsParent(manager);
    u32 size = isParent ? GetMpParentPacketSize(manager) : GetMpChildPacketSize(manager);
    bool hasPeerData = session->perPeerSize != 0;
    u32 headerSize = isParent ? 4 : 2;
    u32 peerHeaderSize = hasPeerData ? PEER_DATA_HEADER_SIZE : 0;
    peerSize = session->perPeerSize * (isParent ? session->field24 + 1 : 1);
    room = size - (peerSize + (headerSize + peerHeaderSize));
    if (size > manager->workBufferStride)
        MpAssertFailed(0x72b);
    manager->field1630 = 0;
    for (int i = 0; i < GetPacketsPerFrame(session); i++) {
        u8 *packet = (u8 *)manager->workBuffer + manager->workBufferStride * i;
        u8 *body = packet + headerSize + peerHeaderSize;
        stop = 1;
        if (packet + size > (u8 *)manager->workBuffer + manager->workBufferSize)
            MpAssertFailed(0x747);
        for (u32 j = 0; j < headerSize; j++)
            packet[j] = 0;
        sender = SelectMpSender(manager);
        if (!sender) {
            if (isParent) {
                SetMpPacketPort(gMpEmptyParentPort, packet, 0);
                SetMpPacketNumber(gMpEmptyParentNumber, packet, 0);
                SetMpPacketDestMask(gMpNoDestination, packet, 0);
            } else {
                SetMpPacketPort(gMpEmptyChildPort, packet, 0);
                SetMpPacketNumber(gMpEmptyChildNumber, packet, 0);
            }
        } else {
            u32 port = sender->port;
            slot = MP_MAX_SEND_REQUESTS;
            sender->base.packetSize = room;
            u32 number = MP_VIRTUALS(sender)->buildPacket(body + peerSize, room);
            if (number >= 0x100)
                MpAssertFailed(0x78f);
            if (isParent) {
                SetMpPacketPort(port, packet, 0);
                SetMpPacketNumber(number, packet, 0);
                SetMpPacketDestMask(GetMpDestMask(manager, sender->destMask, sender->base.doneMask), packet, 0);
            } else {
                SetMpPacketPort(port, packet, 0);
                SetMpPacketNumber(number, packet, 0);
            }
            {
                InterruptLock lock;
                irq = OS_DisableInterrupts();
                for (u32 k = 0; k < MP_MAX_SEND_REQUESTS; k++) {
                    if (!manager->requests[k].sender) {
                        slot = k;
                        break;
                    }
                }
                if (slot >= MP_MAX_SEND_REQUESTS)
                    MpAssertFailed(0x7ac);
                manager->requests[slot].sender = sender;
                manager->requests[slot].packet = number;
                manager->requests[slot].id = manager->field162C;
                if (manager->field162C == -1)
                    manager->field162C = 0;
                else
                    manager->field162C++;
                OS_RestoreInterrupts(irq);
            }
            {
                InterruptLock lock;
                u32 oldIrq = OS_DisableInterrupts();
                manager->field1630++;
                OS_RestoreInterrupts(oldIrq);
            }
            if (IsParent(manager) && !GetMpPeerMask(manager, 0)) {
                CompleteMpSendRequest(manager, manager->requests[slot].id, 0);
            } else if (WM_SetMPDataToPortEx((void *)Wireless_OnPortSend, manager->requests[slot].id, packet, size,
                                            0xffff, MP_WM_PORT, MP_WM_PRIORITY) == MP_WM_OPERATING) {
                stop = 0;
            } else {
                CompleteMpSendRequest(manager, manager->requests[slot].id, 1);
            }
        }
        if (stop)
            return;
    }
}
