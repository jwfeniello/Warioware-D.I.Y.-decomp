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
