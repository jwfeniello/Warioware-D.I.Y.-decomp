#include "wwdiy/multiplayer_calls.h"

/* Parent to a child that has just connected: two MP_RECORD_1 records, 0
 * and 1. The child counts them (MpSRMgr.field1514) and takes part only once
 * it has both. */
void QueueMpGreetingRecords(MpSRMgr *manager, unsigned char aid)
{
    MpRecord record;
    unsigned char number;

    ClearMpRecord(manager, &record);
    record.aid = aid;
    record.kind = MP_RECORD_1;
    for (number = 0; number < 2; number++) {
        record.u.bytes[0] = number;
        EnqueueChannelRecord(manager, &record);
    }
}

/* Parent to the children of a mask: the session is over (probably). */
void QueueMpSessionOverRecords(MpSRMgr *manager, int aidMask)
{
    MpRecord record;
    unsigned char aid;

    ClearMpRecord(manager, &record);
    record.kind = MP_RECORD_2;
    for (aid = 0; aid < MP_MAX_PEERS; aid++) {
        if (aidMask & (1 << aid)) {
            record.aid = aid;
            EnqueueChannelRecord(manager, &record);
        }
    }
}

/* Sender to receiver: this sender takes the receiver the peer has opened. */
void QueueMpClaimRecord(MpSRMgr *manager, const MpRemotePort *port)
{
    MpRecord record;

    ClearMpRecord(manager, &record);
    record.kind = MP_RECORD_CLAIM;
    record.aid = port->aid;
    MP_RECORD_TAG(&record) = port->tag;
    EnqueueChannelRecord(manager, &record);
}

/* Sender to receiver: the transfer with this tag will not go on. */
void QueueMpRejectRecord(MpSRMgr *manager, unsigned char aid, unsigned tag)
{
    MpRecord record;

    ClearMpRecord(manager, &record);
    record.kind = MP_RECORD_REJECT;
    record.aid = aid;
    MP_RECORD_TAG(&record) = tag;
    EnqueueChannelRecord(manager, &record);
}
