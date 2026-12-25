/* The multiplayer send/receive layer of the main binary (0x02018578-
 * 0x02020120): the code the Center (ov005) uses to exchange data with other
 * DS systems over local wireless. Class names come from the RTTI strings at
 * 020c0944-020c0a8f: CMpMgr (the session object, global at 021a2b34),
 * CMpSRMgr (its send/receive manager, CMpMgr + 0x38), and the
 * transfer handles IMpSRHandle, IMpSendHandle, IMpRecvHandle,
 * CMpSimpleSendHandle, CMpSimpleRecvHandle, CMpSRMgr::CSysSendHandle and
 * CMpSRMgr::CSysRecvHandle. Field notes: docs/engine.md (multiplayer).
 *
 * All of this code came from one source file: every check failure calls
 * MpAssertFailed (0x0201856c; it hangs, so it is an assertion failure, and
 * a rename is proposed) with a source line number, and the numbers (320 in
 * CopyBoundedBytes to 3464 in GetEncodedRecordSize) rise with the
 * function addresses.
 *
 * Peers are numbered by their wireless AID: 0 is the parent, 1-15
 * children. A handle moves a block of bytes to or from one peer in packets
 * of packetSize bytes, grouped in windows of windowSize packets. The system
 * handles carry 24-byte MpRecords (control messages) between the managers
 * of the two sides; the simple handles carry the caller's own buffer.
 *
 * Only fields that matched code uses are named; the gaps are padding named
 * after their start offset. MP_FIELD checks each named field's offset when
 * a source includes this header. C and C++ compatible, plain C types only. */
#ifndef WWDIY_MULTIPLAYER_H
#define WWDIY_MULTIPLAYER_H

#define MP_CAT2(a, b) a##b
#define MP_CAT(a, b) MP_CAT2(a, b)
#define MP_FIELD(type, field, offset) \
    typedef char MP_CAT(mp_offset_check_, __LINE__)[ \
        ((unsigned long)&((type *)0)->field == (offset)) ? 1 : -1]
#define MP_CHECK(condition) \
    typedef char MP_CAT(mp_check_, __LINE__)[(condition) ? 1 : -1]

#define MP_MAX_PEERS 16            /* AIDs 0-15 */
#define MP_PARENT_AID 0
#define MP_NO_AID 16               /* MpSRMgr.myAid before a connection */
#define MP_MAX_PLAYERS 10          /* InitChannelBuffers asserts CMpMgr.maxPlayers <= 10 */
#define MP_MAX_HANDLES 16          /* MpSRMgr.senders, MpSRMgr.receivers */

/* ---- Handles ------------------------------------------------------------ */

/* MpSRHandle.state. SetMpHandleRegistered (0x02018774) moves IDLE to
 * REGISTERED, and back: REGISTERED to IDLE, ACTIVE to DONE or FAILED by
 * the succeeded flag. StartMpHandle (0x020187e4) moves REGISTERED
 * to ACTIVE. A handle is busy while REGISTERED or ACTIVE
 * (AssertMpHandleBusy, 0x02018744); ResetMpHandle and the
 * destructors fail an assertion then. */
enum MpHandleState {
    MP_HANDLE_IDLE = 0,
    MP_HANDLE_REGISTERED = 1,
    MP_HANDLE_ACTIVE = 2,
    MP_HANDLE_DONE = 3,
    MP_HANDLE_FAILED = 4
};

/* Ports (MpSendHandle.port, MpRecvHandle.port). Ports 0-12 belong to the
 * caller's handles (RegisterChannelItem and RegisterPendingChannelItem
 * assert port <= 12); 13 and 14 are the managers' own record channels.
 * Records of kinds 8-10 travel on port 14, all others on 13
 * (ServiceSendQueue). */
#define MP_MAX_USER_PORT 12
#define MP_PORT_RECORDS 13
#define MP_PORT_RECORDS_8_TO_10 14

/* Virtual functions of the handles, in vtable order (vtables at 020c0a28
 * IMpSRHandle, 020c0b0c IMpSendHandle, 020c0ab0 IMpRecvHandle, 020c0acc
 * CMpSimpleSendHandle, 020c0a94 CMpSimpleRecvHandle, 020c0aec
 * CSysSendHandle, 020c0a40 CSysRecvHandle). */
typedef struct MpHandleVtable {
    void (*destruct)(void *self);          /* 0x00 */
    void (*destructAndFree)(void *self);   /* 0x04 */
    void (*onReset)(void *self);           /* 0x08 called by ResetChannelRequest; empty in IMpSRHandle */
    void (*update)(void *self);            /* 0x0C senders: UpdateChannelRetryTimer */
    /* 0x10 senders: whether bytes are left to send (HasSimpleDataToSend,
     * HasRecordDataToSend); receivers: take one packet
     * (ReceiveSimplePacket, ReceiveRecordPacket) */
    int (*hasDataToSend)(void *self);
    /* 0x14 senders only: fill the next packet (BuildSimpleSendPacket,
     * BuildRecordPacket) */
    int (*buildPacket)(void *self, void *packet, unsigned capacity);
} MpHandleVtable;

#ifdef __cplusplus
/* The same slots as C++ virtual functions. A call through MpHandleVtable
 * moves `this` into r0 before loading the vtable, a virtual call after, so
 * C++ sources that need the retail order call through this type. */
struct MpHandleVirtuals {
    virtual void destruct();
    virtual void destructAndFree();
    virtual void onReset();
    virtual void update();
    virtual int hasDataToSend();
    virtual int buildPacket(void *packet, unsigned capacity);
};
#define MP_VIRTUALS(handle) ((MpHandleVirtuals *)(handle))
#endif

/* IMpSRHandle, 0x28 bytes: the base of every handle. Its constructor
 * (0x020185d8) clears 0x04-0x0C and 0x1C-0x24. The byte position of
 * packet n is n * packetSize, clamped to size (GetSimpleSendOffset); the
 * record handles carry packetSize - 2 bytes per packet after the 2-byte
 * header (GetRecordSendOffset, GetRecordRecvOffset). */
typedef struct MpSRHandle {
    const MpHandleVtable *vtable;
    int state;                    /* 0x04 enum MpHandleState */
    unsigned size;                /* 0x08 bytes to transfer */
    /* 0x0C bytes transferred so far; SetMpHandleProgress stores it,
     * clamped to size */
    unsigned progress;
    unsigned packetSize;          /* 0x10 bytes per packet, header included */
    /* 0x14 packets done in the current window; GetMpHandlePacketNumber
     * returns window * windowSize + packetIndex */
    unsigned packetIndex;
    unsigned window;              /* 0x18 current window */
    /* 0x1C packets per window; RegisterChannelItem sets 256 */
    unsigned windowSize;
    /* 0x20 set when the transfer has finished: the sender's retry timer
     * stops and IsSendSlotComplete reports completion (probably) */
    unsigned char finished;
    /* 0x21 SetMpHandleRegistered(handle, 0) moves an ACTIVE handle to
     * DONE when set, FAILED when clear */
    unsigned char succeeded;
    unsigned char pad22[2];
    /* 0x24 AIDs that need nothing more: RegisterChannelItem adds every AID
     * that is not connected */
    unsigned doneMask;
} MpSRHandle;
MP_FIELD(MpSRHandle, state, 0x04);
MP_FIELD(MpSRHandle, progress, 0x0C);
MP_FIELD(MpSRHandle, windowSize, 0x1C);
MP_FIELD(MpSRHandle, finished, 0x20);
MP_FIELD(MpSRHandle, doneMask, 0x24);
MP_CHECK(sizeof(MpSRHandle) == 0x28);

/* IMpSendHandle, 0x44 bytes (constructor 0x0201880c). */
typedef struct MpSendHandle {
    MpSRHandle base;
    unsigned port;                 /* 0x28 MP_PORT_... or a user port 0-12 */
    unsigned aid;                  /* 0x2C the lowest goes first (SelectMpSender) */
    /* 0x30 how many rounds the sender waits between two packets when
     * others want to send too: 1 after construction; BuildSimpleSendPacket
     * asserts it is at least 1 (SelectMpSender) */
    unsigned interval;
    /* 0x34 AIDs to send to: 0xFFFF after construction, 255 for the
     * managers' record senders */
    unsigned destMask;
    unsigned waited;               /* 0x38 how many of them have passed */
    /* 0x3C AIDs that confirmed the current window with an MP_RECORD_9 once
     * nothing was left to send; when it covers every AID still served,
     * AckMpSendWindow (0x0201c868) sets finished */
    unsigned windowAckMask;
    /* 0x40 frames without progress; UpdateChannelRetryTimer rewinds the
     * window after 30 */
    unsigned retryTimer;
} MpSendHandle;
MP_FIELD(MpSendHandle, port, 0x28);
MP_FIELD(MpSendHandle, destMask, 0x34);
MP_FIELD(MpSendHandle, windowAckMask, 0x3C);
MP_FIELD(MpSendHandle, retryTimer, 0x40);
MP_CHECK(sizeof(MpSendHandle) == 0x44);

#define MP_SEND_RETRY_FRAMES 30   /* UpdateChannelRetryTimer */

/* CMpSimpleSendHandle: sends the caller's buffer (SetMpSendData,
 * 0x0201896c, sets data and size). */
typedef struct MpSimpleSendHandle {
    MpSendHandle send;
    const unsigned char *data;    /* 0x44 */
    unsigned dataSize;            /* 0x48 */
} MpSimpleSendHandle;
MP_FIELD(MpSimpleSendHandle, data, 0x44);

/* IMpRecvHandle, 0x38 bytes (constructor ConstructMpRecvHandle,
 * 0x02018b58). */
typedef struct MpRecvHandle {
    MpSRHandle base;
    unsigned port;                 /* 0x28 */
    unsigned aid;                  /* 0x2C the lowest goes first (SelectMpSender) */
    /* 0x30 tag of the transfer, set by SetMpRecvTag (not while
     * ACTIVE); QueueOpenChannelRecord announces it to the peer */
    unsigned tag;
    /* 0x34 set when a sender claims the receiver (an MP_RECORD_CLAIM
     * arrives; HandleClaimRecord, 0x0201cf28) */
    unsigned char claimed;
    /* 0x35 set by IsExpectedPacket when a packet arrives ahead of the
     * expected one; TakeMpPacketSkipped (0x02018c2c) reads and clears it */
    unsigned char skipped;
    unsigned char pad36[2];
} MpRecvHandle;
MP_FIELD(MpRecvHandle, port, 0x28);
MP_FIELD(MpRecvHandle, tag, 0x30);
MP_FIELD(MpRecvHandle, skipped, 0x35);
MP_CHECK(sizeof(MpRecvHandle) == 0x38);

/* CMpSimpleRecvHandle: receives into the caller's buffer
 * (SetMpRecvBuffer, 0x02018c48, sets buffer and size). */
typedef struct MpSimpleRecvHandle {
    MpRecvHandle recv;
    unsigned char *buffer;        /* 0x38 */
    unsigned bufferSize;          /* 0x3C */
} MpSimpleRecvHandle;
MP_FIELD(MpSimpleRecvHandle, buffer, 0x38);

/* ---- Records ------------------------------------------------------------ */

/* MpRecord.kind. The payload of each kind, from BuildRecordPacket,
 * MessagesEqual and the functions that build them. */
enum MpRecordKind {
    MP_RECORD_NONE = 0,           /* free storage slot */
    /* bytes[0]: QueueMpGreetingRecords (0x0201ba70) sends one with 0
     * and one with 1 to a child that connects (unknown) */
    MP_RECORD_1 = 1,
    /* no payload: QueueMpSessionOverRecords (0x0201bac4) sends one to
     * each AID of a mask (unknown) */
    MP_RECORD_2 = 2,
    MP_RECORD_PEER_STATE = 3,     /* peer: aid, state, value (UpdateChannelRecordQueue_0201bb20) */
    MP_RECORD_OPEN = 4,           /* tag, port: a receiver was opened (QueueOpenChannelRecord) */
    MP_RECORD_CLOSE = 5,          /* tag: a receiver was closed (QueueCloseChannelRecord) */
    MP_RECORD_CLAIM = 6,          /* tag: a sender took an open receiver (QueueMpClaimRecord) */
    MP_RECORD_REJECT = 7,         /* tag: an open receiver was dropped (EnqueueChannelRecordType7) */
    /* tag, port, packet: a receiver skipped a packet and asks for a resend
     * from `packet` (QueueMpResendRecord); the sender rewinds
     * (HandleResendRecord, 0x0201c788) */
    MP_RECORD_8 = 8,
    /* tag, window, port: a receiver has the whole window
     * (QueueMpWindowDoneRecord), resent every 30 frames until answered;
     * the sender marks the AID (HandleWindowDoneRecord, 0x0201c8e8) and
     * answers with MP_RECORD_10 */
    MP_RECORD_9 = 9,
    /* tag, window, port: the sender's answer to MP_RECORD_9
     * (QueueMpWindowReplyRecord); the receiver stops resending
     * (CancelWindowRecords) and moves to the next window
     * (HandleWindowReplyRecord, 0x0201ce94) */
    MP_RECORD_10 = 10,
    MP_RECORD_KINDS = 11
};

/* A control message, 24 bytes (0x18). Up to 64 wait in
 * MpSRMgr.records. On the air a record is encoded field by field
 * (BuildRecordPacket), 1 + 0-9 bytes (GetEncodedRecordSize). */
typedef struct MpRecord {
    unsigned char kind;           /* enum MpRecordKind */
    unsigned char pad1[3];
    /* 0x04 payload; words for kinds 4-10, bytes for 1 and 3. The record
     * views below name the fields of each kind. */
    union {
        unsigned char bytes[12];
        unsigned int words[3];
        struct {
            unsigned char aid;    /* 0x04 */
            signed char state;    /* 0x05 */
            unsigned short value; /* 0x06 MpPeer.value of that AID */
        } peer;                   /* MP_RECORD_PEER_STATE */
        struct {
            unsigned tag;         /* 0x04 */
            unsigned char port;   /* 0x08 */
            unsigned char pad[3];
            unsigned packet;      /* 0x0C MP_RECORD_8 only */
        } port;                   /* MP_RECORD_OPEN, MP_RECORD_8 */
        struct {
            unsigned tag;         /* 0x04 */
            unsigned window;      /* 0x08 */
            unsigned char port;   /* 0x0C */
        } window;                 /* MP_RECORD_9, MP_RECORD_10 */
    } u;
    unsigned char aid;            /* 0x10 peer the record goes to or came from */
    unsigned char pad11;
    /* 0x12 frames before the record may be sent; ServiceSendQueue only
     * sends records at 0 and CountDownMpRecordDelays counts it down */
    unsigned short delay;
    /* 0x14 resend interval: a sent record with a nonzero interval is
     * queued again (RemoveQueuedRecord) with delay set to
     * it; kind 9 uses 30 */
    unsigned short interval;
    unsigned char pad16[2];
} MpRecord;
MP_FIELD(MpRecord, u, 0x04);
MP_FIELD(MpRecord, aid, 0x10);
MP_FIELD(MpRecord, delay, 0x12);
MP_FIELD(MpRecord, interval, 0x14);
MP_CHECK(sizeof(MpRecord) == 0x18);
#define MP_RECORD_SIZE 24
#define MP_RECORD_TAG(record) ((record)->u.words[0])   /* kinds 4-10 */

/* A packet: a 16-bit header followed by the payload. The system handles
 * keep their sequence tag in the low byte (BuildRecordPacket,
 * ReceiveRecordPacket); SetMpPacketPort and SetMpPacketNumber
 * fill the other bits. */
typedef struct MpPacket {
    unsigned short header;
    unsigned char payload[1];
} MpPacket;
#define MP_PACKET_HEADER_SIZE 2

struct MpSRMgr;

/* CMpSRMgr::CSysSendHandle, 0x50 bytes (constructor 0x020196e4): sends
 * one record. */
typedef struct MpSysSendHandle {
    MpSendHandle send;
    struct MpSRMgr *manager;      /* 0x44 */
    MpRecord *record;             /* 0x48 the record being sent; SetMpRecordToSend sets it and size */
    /* 0x4C sequence number of the record (MpSRMgr.sequence when it was
     * picked); BuildRecordPacket asserts it fits the header's low byte */
    unsigned sequence;
} MpSysSendHandle;
MP_FIELD(MpSysSendHandle, manager, 0x44);
MP_FIELD(MpSysSendHandle, sequence, 0x4C);
MP_CHECK(sizeof(MpSysSendHandle) == 0x50);

/* CMpSRMgr::CSysRecvHandle, 0x5C bytes (constructor 0x02019710):
 * receives records from one peer. */
typedef struct MpSysRecvHandle {
    MpRecvHandle recv;
    struct MpSRMgr *manager;      /* 0x38 */
    /* 0x3C the encoded record as it arrives; once complete, ReceiveRecordPacket
     * replaces it with the decoded MpRecord */
    unsigned char data[MP_RECORD_SIZE];
    unsigned sequence;            /* 0x54 sequence of the record being received */
    unsigned lastSequence;        /* 0x58 sequence of the last complete record; -1 at first */
} MpSysRecvHandle;
MP_FIELD(MpSysRecvHandle, manager, 0x38);
MP_FIELD(MpSysRecvHandle, data, 0x3C);
MP_FIELD(MpSysRecvHandle, lastSequence, 0x58);
MP_CHECK(sizeof(MpSysRecvHandle) == 0x5C);

/* ---- The send/receive manager ------------------------------------------ */

/* A receiver a peer has opened (an MP_RECORD_OPEN record), 12 bytes. A
 * local sender with the same port claims one per destination AID
 * (ClaimChannelEntries). */
typedef struct MpRemotePort {
    unsigned tag;                 /* 0x00 */
    unsigned char aid;            /* 0x04 */
    unsigned char port;           /* 0x05 */
    /* 0x06 set when the claim record for it has been sent
     * (ServiceSendQueue) */
    unsigned char ready;
    unsigned char removed;        /* 0x07 marked for RemoveMarkedChannelEntries */
    MpSendHandle *owner;          /* 0x08 the local sender that claimed it */
} MpRemotePort;
MP_CHECK(sizeof(MpRemotePort) == 0x0C);
#define MP_MAX_REMOTE_PORTS 32

/* One packet of the received-packet ring as PeekMpPacket (0x0201aaec)
 * returns it for DrainReceivedPackets (0x0201d3a0). */
typedef struct MpPacketInfo {
    unsigned char aid;            /* 0x00 sender */
    unsigned char pad1[3];
    MpPacket *packet;             /* 0x04 the slot's data */
    unsigned size;                /* 0x08 bytes */
} MpPacketInfo;
MP_CHECK(sizeof(MpPacketInfo) == 0x0C);

/* What the manager knows about one AID, 12 bytes (SetMpPeer). */
typedef struct MpPeer {
    unsigned char connected;      /* 0x00 */
    unsigned char pad1;
    unsigned short value;         /* 0x02 sent in MP_RECORD_PEER_STATE records */
    /* 0x04 peer data, MpSRMgr.peerDataSize bytes (allocated by
     * AllocMpPeerData, 0x0201abd4) */
    void *data;
    unsigned char updated;        /* 0x08 set by every SetChannelSlotEntry */
    unsigned char changed;        /* 0x09 set when connected or value changed */
    unsigned char padA[2];
} MpPeer;
MP_CHECK(sizeof(MpPeer) == 0x0C);

#define MP_MAX_RECORDS 64

/* A packet handed to WM_SetMPDataToPortEx and not yet confirmed, 16 bytes
 * (MpSRMgr.requests). WirelessUpdate fills a free one (sender == 0) and
 * passes `id` as the callback argument; the send callback
 * (HandlePortSendResult, 0x0201fe10) finds it by id with
 * CompleteMpSendRequest and sets done and failed; ProcessSendResults
 * (0x0201c4c0) then hands the result to the sender. */
typedef struct MpSendRequest {
    MpSendHandle *sender;         /* 0x00 0 = free */
    unsigned packet;              /* 0x04 packet number that was sent (probably) */
    unsigned id;                  /* 0x08 MpSRMgr.field162C when it was sent */
    unsigned char done;           /* 0x0C the send callback ran */
    unsigned char failed;         /* 0x0D the callback reported an error */
    unsigned char padE[2];
} MpSendRequest;
MP_CHECK(sizeof(MpSendRequest) == 0x10);
#define MP_MAX_SEND_REQUESTS 10

/* CMpSRMgr, 0x1718 bytes, at CMpMgr + 0x38 (vtable 020c09b8, constructor
 * ConstructMpSRMgr 0x02019744). */
typedef struct MpSRMgr {
    void *vtable;
    /* 0x04 the local AID: MP_NO_AID after a reset, MP_PARENT_AID on the
     * parent */
    unsigned char myAid;
    unsigned char pad5[3];
    unsigned peerDataSize;        /* 0x08 bytes of MpPeer.data */
    /* 0x0C-0x24: a ring of received packets, packetSlots slots of
     * packetSlotSize bytes (AllocMpPacketRing, 0x0201a870) */
    unsigned char *packetData;    /* 0x0C */
    /* (The ring is filled by HandlePortRecvEvent, 0x0201febc, from WM port
     * receive callbacks, and emptied by DrainReceivedPackets, 0x0201d3a0.) */
    unsigned char *packetAids;    /* 0x10 sender AID of each slot */
    unsigned *packetSizes;        /* 0x14 */
    unsigned packetSlots;         /* 0x18 */
    unsigned packetSlotSize;      /* 0x1C */
    unsigned packetHead;          /* 0x20 next slot to write */
    unsigned packetTail;          /* 0x24 next slot to read; packetSlots when empty */
    MpRemotePort remotePorts[MP_MAX_REMOTE_PORTS]; /* 0x28 */
    unsigned remotePortCount;     /* 0x1A8 */
    MpRecord records[MP_MAX_RECORDS]; /* 0x1AC storage; kind 0 = free */
    MpRecord *queue[MP_MAX_RECORDS];  /* 0x7AC records waiting to be sent, in order */
    unsigned queueCount;          /* 0x8AC */
    unsigned sequence;            /* 0x8B0 next record sequence, 1-255 (NextMpSequence) */
    unsigned char pad8B4[0x8F4 - 0x8B4];
    MpSysSendHandle recordSender;     /* 0x8F4 port 13 */
    MpSysSendHandle recordSender14;   /* 0x944 port 14 */
    MpSysRecvHandle recordReceivers[MP_MAX_PEERS];   /* 0x994 port 13, one per AID */
    MpSysRecvHandle recordReceivers14[MP_MAX_PEERS]; /* 0xF54 port 14 */
    /* 0x1514 count of MP_RECORD_1 records received in order:
     * HandleMpRecord (0x0201c1dc) adds 1 when a kind-1 record
     * carries the current value (a handshake, probably) */
    unsigned char field1514;
    unsigned char field1515;      /* 0x1515 cleared by InitChannelRecords (unknown) */
    /* 0x1516 set when a peer-state record about the local AID has been
     * sent (ServiceSendQueue) */
    unsigned char peerStateSent;
    unsigned char pad1517;
    /* 0x1518 one bit per AID; SetChannelActive clears the bit of a peer
     * that disconnects */
    unsigned short peerBits;
    /* 0x151A set when an MP_RECORD_2 record arrives; UpdateMpSession
     * then ends the child session with error MP_ERROR_ENDED_BY_PARENT (a
     * parent fails an assertion), so kind 2 is probably the parent's
     * "session over" message */
    unsigned char field151A;
    unsigned char pad151B;
    /* 0x151C set when EnqueueChannelRecord finds the queue full */
    unsigned char queueOverflow;
    unsigned char pad151D[3];
    MpPeer peers[MP_MAX_PEERS];   /* 0x1520 */
    MpSendHandle *senders[MP_MAX_HANDLES];   /* 0x15E0 registered senders (RegisterChannelItem) */
    /* 0x1620-0x1628: one buffer of workBufferStride bytes per player
     * (InitChannelBuffers) */
    void *workBuffer;
    unsigned workBufferSize;      /* 0x1624 */
    unsigned workBufferStride;    /* 0x1628 */
    /* 0x162C id for the next MpSendRequest (WirelessUpdate; wraps from
     * 0xFFFFFFFF to 0) */
    int field162C;
    /* 0x1630 sends in flight: WirelessUpdate adds 1 per request,
     * CompleteMpSendRequest takes 1 off (asserting it was not 0),
     * HasMpSendsInFlight tests it */
    int field1630;
    MpSendRequest requests[MP_MAX_SEND_REQUESTS]; /* 0x1634 */
    MpRecvHandle *receivers[MP_MAX_HANDLES]; /* 0x16D4 registered receivers (RegisterPendingChannelItem) */
    /* 0x1714 next receiver tag (QueueOpenChannelRecord); never 0 */
    unsigned nextTag;
} MpSRMgr;
MP_FIELD(MpSRMgr, myAid, 0x04);
MP_FIELD(MpSRMgr, peerDataSize, 0x08);
MP_FIELD(MpSRMgr, packetData, 0x0C);
MP_FIELD(MpSRMgr, packetSlots, 0x18);
MP_FIELD(MpSRMgr, packetTail, 0x24);
MP_FIELD(MpSRMgr, remotePorts, 0x28);
MP_FIELD(MpSRMgr, remotePortCount, 0x1A8);
MP_FIELD(MpSRMgr, records, 0x1AC);
MP_FIELD(MpSRMgr, queue, 0x7AC);
MP_FIELD(MpSRMgr, queueCount, 0x8AC);
MP_FIELD(MpSRMgr, sequence, 0x8B0);
MP_FIELD(MpSRMgr, recordSender, 0x8F4);
MP_FIELD(MpSRMgr, recordSender14, 0x944);
MP_FIELD(MpSRMgr, recordReceivers, 0x994);
MP_FIELD(MpSRMgr, recordReceivers14, 0xF54);
MP_FIELD(MpSRMgr, field1514, 0x1514);
MP_FIELD(MpSRMgr, peerStateSent, 0x1516);
MP_FIELD(MpSRMgr, peerBits, 0x1518);
MP_FIELD(MpSRMgr, queueOverflow, 0x151C);
MP_FIELD(MpSRMgr, peers, 0x1520);
MP_FIELD(MpSRMgr, senders, 0x15E0);
MP_FIELD(MpSRMgr, workBuffer, 0x1620);
MP_FIELD(MpSRMgr, field1630, 0x1630);
MP_FIELD(MpSRMgr, requests, 0x1634);
MP_FIELD(MpSRMgr, field151A, 0x151A);
MP_FIELD(MpSRMgr, receivers, 0x16D4);
MP_FIELD(MpSRMgr, nextTag, 0x1714);
MP_CHECK(sizeof(MpSRMgr) == 0x1718);

/* ---- The session object -------------------------------------------------- */

/* CMpMgr runs the NITRO wireless manager (WM) through a queue of state
 * steps. MpMgr.state is the current state; MpMgr.stateQueue holds the
 * states still to enter, ended by MP_STATE_END. Each step from one state
 * to the next has a handler in the table at 020b76cc (21 entries of
 * {from, to, handler}; LookupMpStepHandler) that makes one WM call:
 * 0->1 WM_Init, 1->0 WM_Finish, 1<->2 enable/disable, 2<->3 power on/off,
 * 3->4 WM_StartScan, 4->3 end scan, 3->5 WM_StartConnectEx, 5->3
 * WM_Disconnect, 5<->6 WM_StartMP/WM_EndMP, 3->7 channel measurement,
 * 7->8 WM_SetParentParameter, 8->9 start parent, 9->8 end parent, 9<->10
 * WM_StartMP/WM_EndMP. Longer moves come from the table at 020b781c
 * (QueueMpStates): 0->3 by 1, 2; 3->0 by 2, 1; 3<->6 by 5;
 * 3->10 by 7, 8, 9; 10->3 by 9, 8, 7. The names of states 1 and 2 are
 * probable: the WM functions their handlers call are not named yet. */
enum MpState {
    MP_STATE_NONE = 0,            /* WM not initialized */
    MP_STATE_INITIALIZED = 1,     /* after WM_Init */
    MP_STATE_ENABLED = 2,         /* probably after WM_Enable */
    MP_STATE_IDLE = 3,            /* powered on; neither parent nor child */
    MP_STATE_SCANNING = 4,        /* child: looking for parents */
    MP_STATE_CHILD_CONNECTED = 5, /* child: after WM_StartConnectEx */
    MP_STATE_CHILD_MP = 6,        /* child: exchanging data */
    MP_STATE_CHANNEL_CHOSEN = 7,  /* parent: least busy channel measured */
    MP_STATE_PARENT_READY = 8,    /* parent: after WM_SetParentParameter */
    MP_STATE_PARENT = 9,          /* parent: started */
    MP_STATE_PARENT_MP = 10,      /* parent: exchanging data */
    MP_STATE_END = 11             /* end marker of MpMgr.stateQueue */
};
#define MP_STATE_QUEUE_SIZE 16

/* Error codes stored by RaiseMpError (0x0201ef74) in
 * MpMgr.pendingError. A later error does not replace an earlier one,
 * except MP_ERROR_FATAL. UpdateMpSession moves the pending error to
 * MpMgr.error one frame after it was raised; while MpMgr.error is set
 * no new state steps are queued. */
enum MpError {
    MP_ERROR_NONE = 0,
    /* WM_Init failed, no channel allowed, or the state queue overflowed */
    MP_ERROR_FATAL = 1,
    MP_ERROR_PARENT_LOST = 3,     /* the chosen parent left the scan results */
    MP_ERROR_ENDED_BY_PARENT = 4, /* an MP_RECORD_2 record arrived (probably) */
    /* a WM call failed, a packet did not fit the receive ring, or the
     * record queue overflowed */
    MP_ERROR_WM_FAILED = 5
};

/* WM_Init is given the 0xF00-byte system buffer (WM_SYSTEM_BUF_SIZE). */
#define MP_WM_SYSTEM_BUFFER_SIZE 0xF00

/* The beacon user data of a parent (WM_SIZE_USER_GAMEINFO is 112 bytes). */
#define MP_GAME_INFO_SIZE 0x70

/* A parent found by scanning, 0xC4 bytes: a WMBssDesc (0xC0 bytes, the
 * WM scan result; only the fields used here are named) and a lifetime. */
typedef struct MpFoundParent {
    unsigned short length;        /* 0x00 */
    unsigned short rssi;          /* 0x02 */
    unsigned char bssid[6];       /* 0x04 MAC address of the parent */
    unsigned char pad0A[0x48 - 0x0A];
    unsigned short tgid;          /* 0x48 gameInfo.tgid (WMGameInfo at 0x40) */
    unsigned char pad4A[0xC0 - 0x4A];
    /* 0xC0 MpMgr.foundParents: frames left before the entry is dropped
     * (0 = empty slot; set to MpMgr.parentLifetime + 60 when a scan result
     * is taken). MpMgr.scanResults: 1 = a new result from the scan
     * callback, 2 = taken (UpdateMpSession). */
    unsigned short timer;
    unsigned short padC2;
} MpFoundParent;
MP_FIELD(MpFoundParent, bssid, 0x04);
MP_FIELD(MpFoundParent, tgid, 0x48);
MP_FIELD(MpFoundParent, timer, 0xC0);
MP_CHECK(sizeof(MpFoundParent) == 0xC4);
#define MP_WM_BSS_DESC_SIZE 0xC0
#define MP_MAX_FOUND_PARENTS 4

/* The WM scan parameters (WMScanParam, 0x20 bytes) as
 * MpStepStartScan (0x0201f840) fills them. */
typedef struct MpScanParam {
    void *scanBuffer;             /* 0x00 MpMgr.scanBuffer */
    unsigned short channel;       /* 0x04 1-16, the next allowed channel each scan */
    unsigned short maxChannelTime; /* 0x06 WM_GetDispersionScanPeriod() */
    unsigned char bssid[6];       /* 0x08 */
    unsigned short rsv[9];        /* 0x0E */
} MpScanParam;
MP_CHECK(sizeof(MpScanParam) == 0x20);

/* What the session knows about one AID, 0x23 bytes, byte fields only
 * (MpMgr.connections; SetMpConnection 0x0201f248 fills it and
 * ClearMpConnections 0x0201e980 clears it). */
typedef struct MpConnection {
    unsigned char field0;
    unsigned char aid;            /* 0x01 */
    unsigned char ssid[24];       /* 0x02 the child's SSID data (WM_SIZE_CHILD_SSID, probably) */
    unsigned char macAddress[6];  /* 0x1A */
    unsigned char connected;      /* 0x20 */
    unsigned char connectedEvent; /* 0x21 set when the AID connects */
    unsigned char disconnectedEvent; /* 0x22 set when it disconnects */
} MpConnection;
MP_CHECK(sizeof(MpConnection) == 0x23);

/* CMpMgr, 0x23D4 bytes (vtable 020c09d8, constructor ConstructMpMgr
 * 0x0201d5a0). One exists at a time: GetOrCreateMpMgr
 * (0x0201d754) allocates it into gMpMgr (021a2b34) on first use and
 * DeleteGlobalMpMgr (0x0201d798) deletes it. 0x20-0x35 is a
 * configuration block: GetMpConfig (0x0201eb90) returns its address
 * (asserting wmBuffer is not allocated yet) and InitMpConfig
 * (0x0201d7d0) writes the defaults given below. */
typedef struct MpMgr {
    void *vtable;
    unsigned char pad4[0x0C - 0x4];  /* 0x04, 0x08 cleared by the constructor */
    /* 0x0C-0x1C allocated by AllocMpWmBuffers (0x0201d954), 32-byte
     * aligned; UpdateMpSession does nothing while wmBuffer is 0 */
    void *wmBuffer;               /* 0x0C WM_Init's system buffer, MP_WM_SYSTEM_BUFFER_SIZE */
    void *mpRecvBuffer;           /* 0x10 */
    unsigned mpRecvBufferSize;    /* 0x14 */
    void *mpSendBuffer;           /* 0x18 */
    unsigned mpSendBufferSize;    /* 0x1C */
    unsigned ggid;                /* 0x20 default 0x3FFF23 (the range of the SDK samples) */
    /* 0x24 default 15. The MP buffer sizes count it as the number of
     * children (the parent's receive buffer holds field24 child packets,
     * GetMpParentPacketSize adds perPeerSize * (field24 + 1)), so it is
     * probably WM's maxEntry; AllocMpPacketRing sizes the packet
     * ring as field24 * maxPlayers * 4 slots */
    unsigned char field24;
    /* 0x25 default 4: how many MpMgr.foundParents slots are searched
     * (ConnectToChosenParent) */
    unsigned char foundParentSlots;
    /* 0x26 default 900: a found parent is dropped after this many frames
     * plus 60 without a new scan result */
    unsigned short parentLifetime;
    /* 0x28 default 0: bytes added to both MP buffer sizes for each of
     * field24 + 1 AIDs (unknown) */
    unsigned perPeerSize;
    /* 0x2C, 0x30 default 4: data bytes per MP packet of the parent and
     * of a child (probably WM's parentMaxSize and childMaxSize).
     * GetMpParentPacketSize (0x0201d3ec) and GetMpChildPacketSize (0x0201d454)
     * add the packet headers to them, and AllocMpWmBuffers sizes the
     * parent's send and the child's receive buffer from the first and the
     * parent's receive and the child's send buffer from the second.
     * SelectMpPacketDataSize (0x0201d820) raises both to the largest
     * even size that still fits */
    unsigned parentDataSize;
    unsigned childDataSize;
    unsigned char maxPlayers;     /* 0x34 at most MP_MAX_PLAYERS; default 1 */
    unsigned char dmaChannel;     /* 0x35 default 3; WM_Init's DMA number */
    unsigned char pad36[2];
    MpSRMgr sr;                   /* 0x38 */
    /* 0x1750 the send/receive manager in use: SetMpSRMgr
     * (0x0201d8cc) stores its argument, or &sr when it is 0 */
    MpSRMgr *srMgr;
    /* 0x1754 a session key, given to StartMpParentSession (parent) or
     * StartMpChildSearch (child): a parent puts it first in its
     * beacon game info and a child compares the first word of a parent's
     * game info with it (HandleScanResult, 0x02020120) */
    unsigned sessionValue;
    /* 0x1758 the parent's beacon game info; StartMpParentSession sets its
     * first word to sessionValue and stages it (stagedGameInfo) */
    unsigned char gameInfo[MP_GAME_INFO_SIZE];
    unsigned char field17C8;      /* 0x17C8 copy of field17C9 taken by LatchChannelFlag */
    unsigned char field17C9;      /* 0x17C9 0xFF after construction */
    MpConnection connections[MP_MAX_PEERS]; /* 0x17CA */
    unsigned char pad19FA[2];
    /* 0x19FC room for a 32-byte aligned WMParentParam (0x40 bytes);
     * member constructor 0x0201d67c sets parentParam */
    unsigned char parentParamBuffer[0x60];
    /* 0x1A5C points into parentParamBuffer; HandleMeasureChannelResult writes the
     * chosen channel to its offset 0x32 (WMParentParam.channel), and
     * 0x020208ec reads the TGID at 0x0C */
    unsigned char *parentParam;
    /* 0x1A60, 0x1A61 StartMpParentSession's flag (0 after construction);
     * with acceptingChildren set 0x020208ec passes WM_ATTR_FLAG_ENTRY to
     * WM_SetGameInfo */
    unsigned char field1A60;
    unsigned char acceptingChildren;
    unsigned char entryChanged;   /* 0x1A62 the entry flag changed (0x020208ec) */
    unsigned char pad1A63;
    /* 0x1A64 the buffer handed to WM_SetGameInfo (0x020208ec), copied from
     * stagedGameInfo */
    unsigned char wmGameInfo[MP_GAME_INFO_SIZE];
    unsigned char stagedGameInfo[MP_GAME_INFO_SIZE]; /* 0x1AD4 */
    unsigned char gameInfoChanged; /* 0x1B44 new game info waits in stagedGameInfo */
    unsigned char gameInfoSetBusy; /* 0x1B45 a WM_SetGameInfo call is under way */
    /* 0x1B46, 0x1B47 set by the WM_SetGameInfo callback
     * HandleSetGameInfoResult (0x0201ff60): it ran, and it reported an
     * error, so the game info is sent again */
    unsigned char gameInfoSetDone;
    unsigned char gameInfoSetRetry;
    /* 0x1B48-0x1B4C channel measurement (HandleMeasureChannelResult 0x0201fc80):
     * the lowest CCA busy ratio seen, the channels (bit n = channel n + 1)
     * that had it, and where the round-robin choice among them starts */
    unsigned short bestBusyRatio;
    unsigned short bestChannels;
    unsigned char nextChannel;
    unsigned char pad1B4D[3];
    /* 0x1B50 room for a 32-byte aligned WMBssDesc (scanBuffer) and a
     * 32-byte aligned WMScanParam (scanParam); member constructor
     * 0x0201d690 sets both pointers */
    unsigned char scanBufferSpace[0xE0];
    void *scanBuffer;             /* 0x1C30 */
    unsigned char scanParamSpace[0x40];
    MpScanParam *scanParam;       /* 0x1C74 */
    unsigned char pad1C78[0x1C90 - 0x1C78];
    /* 0x1C90-0x1C92 reconnecting as a child (UpdateMpSession):
     * reconnectRequested is taken when the session is IDLE and about to
     * connect; reconnecting is then set, and cleared again (with
     * field1C92, a count of reconnects, raised) when a reset ends in
     * IDLE. ConnectToChosenParent clears all three. */
    unsigned char reconnecting;
    unsigned char reconnectRequested;
    unsigned char field1C92;
    unsigned char pad1C93;
    MpFoundParent foundParents[MP_MAX_FOUND_PARENTS]; /* 0x1C94 */
    MpFoundParent scanResults[MP_MAX_FOUND_PARENTS];  /* 0x1FA4 written by the scan callback */
    MpFoundParent chosenParent;   /* 0x22B4 the parent to connect to */
    int state;                    /* 0x2378 enum MpState */
    int stateQueue[MP_STATE_QUEUE_SIZE]; /* 0x237C MP_STATE_END after the last */
    /* 0x23BC a WM call for the next state step is in flight; with
     * stateQueue[0] != MP_STATE_END the session is busy (IsMpStepPending) */
    unsigned char stepBusy;
    unsigned char stepDone;       /* 0x23BD the call's callback ran; AdvanceChannelEntry acts on it */
    unsigned char stepFailed;     /* 0x23BE the call failed; the state stays */
    /* 0x23BF a step or an error is pending (UpdateMpBusyFlag) */
    unsigned char busy;
    unsigned char shuttingDown;   /* 0x23C0 UpdateChannelState winds the session down to NONE */
    unsigned char scanning;       /* 0x23C1 a WM_StartScan is running */
    unsigned char field23C2;      /* 0x23C2 on reaching IDLE, ResetMpToIdle runs */
    unsigned char parentMode;     /* 0x23C3 set by StartChannelSession (parent session) */
    unsigned char childMode;      /* 0x23C4 set by RequestChannelClose_0201de8c (child search) */
    unsigned char field23C5;      /* 0x23C5 set by EndMpParentSession */
    unsigned char field23C6;
    unsigned char pad23C7;
    int pendingError;             /* 0x23C8 enum MpError, raised this frame */
    int error;                    /* 0x23CC enum MpError, in effect */
    unsigned char errorRaised;    /* 0x23D0 set with pendingError; delays it one frame */
    /* 0x23D1-0x23D3 a reset after an error (UpdateMpSession): requested,
     * finished, and whether it failed */
    unsigned char resetting;
    unsigned char resetDone;
    unsigned char resetFailed;
} MpMgr;
MP_FIELD(MpMgr, wmBuffer, 0x0C);
MP_FIELD(MpMgr, mpSendBufferSize, 0x1C);
MP_FIELD(MpMgr, ggid, 0x20);
MP_FIELD(MpMgr, field24, 0x24);
MP_FIELD(MpMgr, parentLifetime, 0x26);
MP_FIELD(MpMgr, parentDataSize, 0x2C);
MP_FIELD(MpMgr, maxPlayers, 0x34);
MP_FIELD(MpMgr, dmaChannel, 0x35);
MP_FIELD(MpMgr, sr, 0x38);
MP_FIELD(MpMgr, srMgr, 0x1750);
MP_FIELD(MpMgr, gameInfo, 0x1758);
MP_FIELD(MpMgr, field17C8, 0x17C8);
MP_FIELD(MpMgr, connections, 0x17CA);
MP_FIELD(MpMgr, parentParamBuffer, 0x19FC);
MP_FIELD(MpMgr, parentParam, 0x1A5C);
MP_FIELD(MpMgr, field1A60, 0x1A60);
MP_FIELD(MpMgr, entryChanged, 0x1A62);
MP_FIELD(MpMgr, wmGameInfo, 0x1A64);
MP_FIELD(MpMgr, stagedGameInfo, 0x1AD4);
MP_FIELD(MpMgr, gameInfoChanged, 0x1B44);
MP_FIELD(MpMgr, gameInfoSetDone, 0x1B46);
MP_FIELD(MpMgr, bestBusyRatio, 0x1B48);
MP_FIELD(MpMgr, nextChannel, 0x1B4C);
MP_FIELD(MpMgr, scanBufferSpace, 0x1B50);
MP_FIELD(MpMgr, scanBuffer, 0x1C30);
MP_FIELD(MpMgr, scanParam, 0x1C74);
MP_FIELD(MpMgr, reconnecting, 0x1C90);
MP_FIELD(MpMgr, foundParents, 0x1C94);
MP_FIELD(MpMgr, scanResults, 0x1FA4);
MP_FIELD(MpMgr, chosenParent, 0x22B4);
MP_FIELD(MpMgr, state, 0x2378);
MP_FIELD(MpMgr, stateQueue, 0x237C);
MP_FIELD(MpMgr, stepBusy, 0x23BC);
MP_FIELD(MpMgr, busy, 0x23BF);
MP_FIELD(MpMgr, parentMode, 0x23C3);
MP_FIELD(MpMgr, pendingError, 0x23C8);
MP_FIELD(MpMgr, error, 0x23CC);
MP_FIELD(MpMgr, errorRaised, 0x23D0);
MP_FIELD(MpMgr, resetFailed, 0x23D3);
MP_CHECK(sizeof(MpMgr) == 0x23D4);

#endif
