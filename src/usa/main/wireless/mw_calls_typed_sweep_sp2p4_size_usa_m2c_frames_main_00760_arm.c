/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QueueMpResendRecord main_0201bd80_usa_m2c_sweep_sp2p4_frame_18_s
#define QueueMpWindowDoneRecord main_0201bde8_usa_m2c_sweep_sp2p4_frame_16_s
#define QueueMpWindowReplyRecord main_0201be58_usa_m2c_sweep_sp2p4_frame_18_s
#define ClearMpRecord target_0201b554
#define IsMpRecordQueued target_0201b97c
#define EnqueueChannelRecord target_0201b9c4
/* NAMES END */
#include "wwdiy/multiplayer_calls.h"

/* Receiver to sender: a packet is missing, go back to the one this receiver
 * waits for. Not sent while the same request still waits. */
void QueueMpResendRecord(MpSRMgr *manager, MpRecvHandle *receiver)
{
    MpRecord record;

    ClearMpRecord(manager, &record);
    record.kind = MP_RECORD_8;
    record.aid = (signed char)receiver->aid;
    record.u.port.tag = receiver->tag;
    record.u.port.port = (signed char)receiver->port;
    record.u.port.packet = receiver->base.packetIndex;
    if (IsMpRecordQueued(manager, &record) == 0) {
        EnqueueChannelRecord(manager, &record);
    }
}

/* Receiver to sender: the whole window has arrived. Sent again every 30
 * frames until the sender answers. */
void QueueMpWindowDoneRecord(MpSRMgr *manager, MpRecvHandle *receiver)
{
    MpRecord record;

    ClearMpRecord(manager, &record);
    record.kind = MP_RECORD_9;
    record.aid = (signed char)receiver->aid;
    record.u.window.tag = receiver->tag;
    record.u.window.window = receiver->base.window;
    record.u.window.port = (signed char)receiver->port;
    if (IsMpRecordQueued(manager, &record) == 0) {
        record.interval = MP_SEND_RETRY_FRAMES;
        EnqueueChannelRecord(manager, &record);
    }
}

/* Sender to receiver: the answer to that record. */
void QueueMpWindowReplyRecord(MpSRMgr *manager, unsigned char aid, unsigned tag, unsigned window,
                               int port)
{
    MpRecord record;

    ClearMpRecord(manager, &record);
    record.kind = MP_RECORD_10;
    record.aid = aid;
    record.u.window.tag = tag;
    record.u.window.window = window;
    record.u.window.port = (signed char)port;
    if (IsMpRecordQueued(manager, &record) == 0) {
        EnqueueChannelRecord(manager, &record);
    }
}
