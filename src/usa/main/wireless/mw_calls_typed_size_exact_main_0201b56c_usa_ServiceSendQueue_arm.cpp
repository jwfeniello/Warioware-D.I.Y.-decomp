/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ServiceSendQueue main_0201b56c_usa_ServiceSendQueue
#define MpAssertFailed target_0201856c
#define IsChannelRegistered target_02019c30
#define RemoveQueuedRecord target_0201bfc8
#define ResetMpHandle target_020186dc
#define SetRecordAndSize target_0201b79c
#define GetActiveChannelMask_0201996c target_0201996c
#define AssertMpHandleBusy target_02018744
#define RegisterChannelItem target_020199fc
#define NextSequenceNumber target_0201c338
/* NAMES END */
#include "wwdiy/multiplayer.h"
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

/* whether `sender` is in the manager's sender list */
extern "C" int IsChannelRegistered(MpSRMgr *manager, MpSysSendHandle *sender);
/* removes a record from the queue (and queues it again if it repeats) */
extern "C" void RemoveQueuedRecord(MpSRMgr *manager, MpRecord *record);
extern "C" void ResetMpHandle(MpSysSendHandle *sender);
extern "C" void MpAssertFailed(int line);
/* sets the record to send and the size of its encoding */
extern "C" void SetRecordAndSize(MpSysSendHandle *sender, MpRecord *record);
extern "C" u32 GetActiveChannelMask_0201996c(MpSRMgr *manager, int includeSelf);
extern "C" void AssertMpHandleBusy(MpSysSendHandle *sender, int busy);
extern "C" void RegisterChannelItem(MpSRMgr *manager, MpSysSendHandle *sender);
/* advances *sequence: 1-255, then back to 1 */
extern "C" void NextSequenceNumber(MpSRMgr *manager, u32 *sequence);

/* The AIDs `aid` stands for that are connected */
static inline u32 AidMask(MpSRMgr *manager, u32 aid) {
    u32 m = 1 << aid;
    return GetActiveChannelMask_0201996c(manager, 0) & m;
}

/* Records of kinds 8-10 go through the port-14 sender. */
#pragma always_inline on
static inline bool IsPort14Record(MpRecord *record) {
    switch (record->kind) {
    case 8:
    case 9:
    case 10:
        return true;
    }
    return false;
}

/* Runs one of the manager's record senders once it is no longer listed
 * (its previous record has gone out): finishes the previous record (a sent
 * peer state about the local AID sets peerStateSent, a sent claim marks
 * its remote port ready) and removes it from the queue, resets the sender,
 * then picks the first queued record that is not delayed and belongs to
 * this sender's port, sends it to its AID with the next sequence number
 * and lists the sender again. */
extern "C" void ServiceSendQueue(MpSRMgr *manager, MpSysSendHandle *sender) {
    if (IsChannelRegistered(manager, sender) != 0)
        return;
    MpRecord *sent = sender->record;
    if (sent != 0) {
        switch (sent->kind) {
        case MP_RECORD_PEER_STATE:
            if (sent->u.peer.aid == manager->myAid)
                manager->peerStateSent = 1;
            break;
        case MP_RECORD_CLAIM: {
            u32 i;
            u32 n = manager->remotePortCount;
            for (i = 0; i < n; i++) {
                MpRemotePort *port = &manager->remotePorts[i];
                if (port->tag == MP_RECORD_TAG(sent) && sent->aid == port->aid) {
                    port->ready = 1;
                    break;
                }
            }
            break;
        }
        }
        RemoveQueuedRecord(manager, sent);
    }
    ResetMpHandle(sender);
    if (manager->queueCount == 0)
        return;
    MpRecord *found = 0;
    for (u32 i = 0; i < manager->queueCount; i++) {
        if (manager->queue[i] == 0)
            MpAssertFailed(2980);
        MpRecord *record = manager->queue[i];
        if (record->delay != 0)
            continue;
        if (sender->send.port == MP_PORT_RECORDS_8_TO_10) {
            if (IsPort14Record(record)) {
                found = record;
                break;
            }
        } else if (!IsPort14Record(record)) {
            found = record;
            break;
        }
    }
    if (found == 0)
        return;
    u32 aid = found->aid;
    if (aid >= MP_MAX_PEERS || manager->peers[aid].connected == 0) {
        MpAssertFailed(3013);
        return;
    }
    found->delay = found->interval;
    SetRecordAndSize(sender, found);
    sender->sequence = manager->sequence;
    u32 mask = AidMask(manager, found->aid);
    AssertMpHandleBusy(sender, 0);
    sender->send.destMask = mask;
    if (mask == 0)
        MpAssertFailed(3036);
    RegisterChannelItem(manager, sender);
    NextSequenceNumber(manager, &manager->sequence);
}
