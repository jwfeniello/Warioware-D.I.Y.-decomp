/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WirelessUpdate main_0201a108_usa_WirelessUpdate
#define SetMpPacketPort target_0201a67c
#define SetMpPacketNumber target_0201a6dc
#define MpAssertFailed target_0201856c
#define ServiceSendQueue target_0201b56c
#define SelectMpSender target_0201c9d4
#define SetMpPacketDestMask target_0201a73c
#define CompleteMpSendRequest target_0201c3f8
#define OS_DisableInterrupts target_02094b6c
#define OS_RestoreInterrupts target_02094b80
#define DrainReceivedPackets target_0201d3a0
#define GetMpPeerValue target_0201a64c
#define QueuePeerStateRecords target_0201bb20
#define RemoveMarkedChannelEntries target_0201af2c
#define UpdateMpReceivers target_0201cce4
#define QueueMpSessionOverRecords target_0201bac4
#define CountDownMpRecordDelays target_0201b520
#define UpdateChildStates target_0201ace4
#define HasMpSendsInFlight target_0201d4f8
#define ProcessSendResults target_0201c4c0
#define IsWirelessPeerIdle target_0201d4bc
#define GetMpParentPacketSize target_0201d3ec
#define GetMpChildPacketSize target_0201d454
#define GetMpDestMask target_0201c684
#define GetMpPeerMask target_0201996c
#define WM_SetMPDataToPortEx target_0209f914
#define Wireless_OnPortSend target_0201fdf4
#define gMpMgr target_021a2b34
/* NAMES END */
#include "wwdiy/multiplayer_calls.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern "C" {
/* 020c090c: header values of an empty packet, then the limits used here as
 * numbers. Which of them the code reads from memory is as in retail. */
struct MpPacketConstants {
    u16 noDestination;             /* 0x00 an empty packet of a parent is for no AID */
    u16 childNumber;               /* 0x02 packet number 0 */
    u16 parentNumber;              /* 0x04 packet number 0 */
    u16 childPort;                 /* 0x06 port 15: no handle */
    u16 parentPort;                /* 0x08 port 15 */
    u8 pad0A[0x1C - 0x0A];
    s32 packetsPerFrame;           /* 0x1C 1: the most packets sent in one frame */
};
#define gMpPacketConstants target_020c090c
extern MpPacketConstants gMpPacketConstants;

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
void SetMpPacketPort(const u16 *value, u8 *packet, int reverseBytes);
void SetMpPacketNumber(const u16 *value, u8 *packet, int reverseBytes);
void SetMpPacketDestMask(const u16 *value, u8 *packet, int reverseBytes);
u16 GetMpDestMask(MpSRMgr *manager, u32 destMask, u32 doneMask);
int GetMpPeerMask(MpSRMgr *manager, int includeSelf);
void CompleteMpSendRequest(MpSRMgr *manager, u32 id, int failed);
int WM_SetMPDataToPortEx(void *callback, u32 argument, u8 *data, u32 size, int destMask, int port,
                         int priority);
void Wireless_OnPortSend(void);
}

/* manager->requests through its offset: the plain index, and even a
 * sizeof in the loop, compile differently. */
#define REQUESTS_OFFSET 0x1634
MP_FIELD(MpSRMgr, requests, REQUESTS_OFFSET);

#define MP_WM_PORT 12
#define MP_WM_PRIORITY 2

/* One frame of the send/receive manager: takes the packets that arrived,
 * tells the parent when this child is ready, looks after the receivers and
 * the records, and, once the last packets are confirmed, sends the next. A
 * packet has a header (port and number; from a parent also the AIDs it is
 * for), room for perPeerSize bytes of each system, and the data of the
 * sender chosen by SelectMpSender. With nothing to send, one empty packet
 * is prepared but not sent. */
extern "C" void WirelessUpdate(MpSRMgr *manager) {
    MpMgr *session = gMpMgr;
    DrainReceivedPackets(manager);
    if (manager->field1515 == 0 && manager->myAid != MP_NO_AID) {
        if (manager->myAid == MP_PARENT_AID) {
            manager->field1515 = 1;
        } else {
            u32 irq = OS_DisableInterrupts();
            if (manager->field1514 >= 2 && GetMpPeerValue(manager, MP_PARENT_AID) != 0) {
                manager->field1515 = 1;
                QueuePeerStateRecords(manager, manager->myAid, 1);
            }
            OS_RestoreInterrupts(irq);
        }
    }
    RemoveMarkedChannelEntries(manager);
    UpdateMpReceivers(manager);
    if (manager->peerBits != 0) {
        QueueMpSessionOverRecords(manager, manager->peerBits);
        manager->peerBits = 0;
    }
    CountDownMpRecordDelays(manager);
    UpdateChildStates(manager);
    if (HasMpSendsInFlight(manager) != 0)
        return;
    ProcessSendResults(manager);
    if (IsWirelessPeerIdle(manager) == 0)
        return;
    ServiceSendQueue(manager, &manager->recordSender);
    ServiceSendQueue(manager, &manager->recordSender14);
    int isParent = manager->myAid == MP_PARENT_AID;
    u32 size = isParent ? GetMpParentPacketSize(manager) : GetMpChildPacketSize(manager);
    u32 headerSize = isParent ? 4 : 2;
    u32 extraSize = session->perPeerSize * (isParent ? session->field24 + 1 : 1);
    u32 room = size - (extraSize + headerSize);
    if (size > manager->workBufferStride)
        MpAssertFailed(0x72b);
    manager->field1630 = 0;
    for (int i = 0;; i++) {
        int limit = session->maxPlayers;
        if (limit < gMpPacketConstants.packetsPerFrame)
            limit = gMpPacketConstants.packetsPerFrame;
        if (!(i < limit))
            break;
        u8 *packet = (u32)manager->workBuffer + manager->workBufferStride * i + (u8 *)0;
        if ((u32)(packet + size) > (u32)manager->workBuffer + manager->workBufferSize)
            MpAssertFailed(0x747);
        u8 *body = packet + headerSize;
        int stop = 1;
        for (u32 j = 0; j < headerSize; j++)
            packet[j] = 0;
        MpSendHandle *sender = SelectMpSender(manager);
        if (sender == 0) {
            if (isParent) {
                SetMpPacketPort(&gMpPacketConstants.parentPort, packet, 0);
                SetMpPacketNumber(&gMpPacketConstants.parentNumber, packet, 0);
                SetMpPacketDestMask(&gMpPacketConstants.noDestination, packet, 0);
            } else {
                SetMpPacketPort(&gMpPacketConstants.childPort, packet, 0);
                SetMpPacketNumber(&gMpPacketConstants.childNumber, packet, 0);
            }
        } else {
            u32 port = sender->port;
            u32 slot = MP_MAX_SEND_REQUESTS;
            sender->base.packetSize = room;
            u32 number = sender->base.vtable->buildPacket(sender, body + extraSize, room);
            if (number >= 0x100)
                MpAssertFailed(0x78f);
            if (isParent) {
                u16 portBits = port;
                SetMpPacketPort(&portBits, packet, 0);
                u16 numberBits = number;
                SetMpPacketNumber(&numberBits, packet, 0);
                u16 destBits = GetMpDestMask(manager, sender->destMask, sender->base.doneMask);
                SetMpPacketDestMask(&destBits, packet, 0);
            } else {
                u16 portBits = port;
                SetMpPacketPort(&portBits, packet, 0);
                u16 numberBits = number;
                SetMpPacketNumber(&numberBits, packet, 0);
            }
            u32 irq = OS_DisableInterrupts();
            for (u32 k = 0; k < MP_MAX_SEND_REQUESTS; k++) {
                if (*(MpSendHandle **)((u8 *)manager + (REQUESTS_OFFSET + k * 16)) == 0) {
                    slot = k;
                    break;
                }
            }
            if (slot >= MP_MAX_SEND_REQUESTS)
                MpAssertFailed(0x7ac);
            MpSendRequest *request =
                (MpSendRequest *)((u8 *)manager + slot * sizeof(MpSendRequest) + REQUESTS_OFFSET);
            request->sender = sender;
            request->packet = number;
            request->id = manager->field162C;
            manager->field162C = manager->field162C == -1 ? 0 : manager->field162C + 1;
            OS_RestoreInterrupts(irq);
            irq = OS_DisableInterrupts();
            manager->field1630++;
            OS_RestoreInterrupts(irq);
            if (manager->myAid == MP_PARENT_AID && GetMpPeerMask(manager, 0) == 0) {
                CompleteMpSendRequest(manager, request->id, 0);
            } else if (WM_SetMPDataToPortEx((void *)Wireless_OnPortSend,
                                            request->id, packet, (u16)size, 0xffff, MP_WM_PORT,
                                            MP_WM_PRIORITY) == MP_WM_OPERATING) {
                stop = 0;
            } else {
                CompleteMpSendRequest(manager, request->id, 1);
            }
        }
        if (stop)
            return;
    }
}
