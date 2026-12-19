/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AssertMpHandleBusy main_02018744_usa_m2c
#define GetMpBytesLeft main_02018be8_usa_m2c
#define HasRecordDataToSend main_02018d94_usa_m2c
#define StartMpHandle main_020187e4_usa_m2c
#define GetRecordSendOffset main_02018dc0_usa_m2c
#define SetMpSendData main_0201896c_usa_m2c
#define SetMpRecvBuffer main_02018c48_usa_m2c
#define DestructMpSRHandleBase main_02018698_usa_m2c
#define GetSimpleSendOffset main_020189dc_usa_m2c
#define HasSimpleDataToSend main_020189b0_usa_m2c
#define GetSimpleRecvOffset main_02018d64_usa_m2c
#define DeleteMpSRHandle main_0201864c_usa_m2c
#define RewindMpSendHandle main_02018934_usa_m2c
#define DestructMpSRHandle main_02018608_usa_m2c
#define GetRecordRecvOffset main_0201966c_usa_m2c
#define MpAssertFailed main_0201856c_usa_m2c
#define SetMpRecvTag main_02018c00_usa_m2c
#define OperatorDelete_02002878 target_02002878
#define GetMpHandlePacketNumber target_02018a0c
/* NAMES END */
#include "wwdiy/multiplayer_calls.h"

#define CheckFailed target_0201856c      /* MpAssertFailed, below */
void OperatorDelete_02002878(void *memory);
unsigned target_020189dc(MpSRHandle *handle, unsigned packet); /* GetSimpleSendOffset, below */
unsigned target_02018dc0(MpSRHandle *handle, unsigned packet); /* GetRecordSendOffset, below */
extern const MpHandleVtable target_020c0a28;
#define gMpSRHandleVtable target_020c0a28

/* Checks whether a handle is busy (registered or transferring), as
 * `expected` says. */
void AssertMpHandleBusy(MpSRHandle *handle, int expected)
{
    int state = handle->state;
    int busy = 1;

    if (state != MP_HANDLE_REGISTERED && state != MP_HANDLE_ACTIVE) {
        busy = 0;
    }
    if (expected == busy) {
        return;
    }
    CheckFailed(0x206);
}

/* The bytes still to transfer. */
int GetMpBytesLeft(MpSRHandle *handle)
{
    unsigned progress = handle->progress;
    unsigned size = handle->size;

    if (size > progress) {
        return size - progress;
    }
    return 0;
}

/* CSysSendHandle: whether a packet of the record is left to send. */
int HasRecordDataToSend(MpSRHandle *handle)
{
    unsigned size = handle->size;

    if (target_02018dc0(handle, GetMpHandlePacketNumber(handle)) < size) {
        return 1;
    }
    return 0;
}

/* A registered handle starts its transfer. */
void StartMpHandle(MpSRHandle *handle)
{
    if (handle->state != MP_HANDLE_REGISTERED) {
        CheckFailed(0x22C);
    }
    handle->state = MP_HANDLE_ACTIVE;
}

/* CSysSendHandle: where packet `packet` begins in the encoded record, at
 * most its end. A packet carries 2 bytes less than its size, for the
 * header. The smaller number is chosen by its address, like std::min; so
 * in the three like it. */
unsigned GetRecordSendOffset(MpSRHandle *handle, int packet)
{
    unsigned position;
    unsigned size;
    unsigned *smaller;

    size = handle->size;
    position = packet * (handle->packetSize - MP_PACKET_HEADER_SIZE);
    if (size < position) {
        smaller = &size;
    } else {
        smaller = &position;
    }
    return *smaller;
}

/* Sets the data a simple sender is to send. It must not be busy. */
void SetMpSendData(MpSimpleSendHandle *sender, const unsigned char *data, unsigned size)
{
    int state = sender->send.base.state;
    int busy = 1;

    if (state != MP_HANDLE_REGISTERED && state != MP_HANDLE_ACTIVE) {
        busy = 0;
    }
    if (busy != 0) {
        CheckFailed(0x29C);
    }
    sender->data = data;
    sender->dataSize = size;
    sender->send.base.size = size;
}

/* Sets the buffer a simple receiver is to fill. It must not be busy. */
void SetMpRecvBuffer(MpSimpleRecvHandle *receiver, unsigned char *buffer, unsigned size)
{
    int state = receiver->recv.base.state;
    int busy = 1;

    if (state != MP_HANDLE_REGISTERED && state != MP_HANDLE_ACTIVE) {
        busy = 0;
    }
    if (busy != 0) {
        CheckFailed(0x328);
    }
    receiver->buffer = buffer;
    receiver->bufferSize = size;
    receiver->recv.base.size = size;
}

/* The destructor of every handle, as its derived classes call it. A busy
 * handle must not be destroyed. */
MpSRHandle *DestructMpSRHandleBase(MpSRHandle *handle)
{
    int state;
    int busy;

    handle->vtable = &gMpSRHandleVtable;
    state = handle->state;
    busy = 1;
    if (state != MP_HANDLE_REGISTERED && state != MP_HANDLE_ACTIVE) {
        busy = 0;
    }
    if (busy != 0) {
        CheckFailed(0x1E5);
    }
    return handle;
}

/* Simple sender: where packet `packet` begins in the data, at most its
 * end. */
unsigned GetSimpleSendOffset(MpSRHandle *handle, int packet)
{
    unsigned position;
    unsigned size;
    unsigned *smaller;

    size = handle->size;
    position = packet * handle->packetSize;
    if (size < position) {
        smaller = &size;
    } else {
        smaller = &position;
    }
    return *smaller;
}

/* Simple sender: whether a packet is left to send. */
int HasSimpleDataToSend(MpSRHandle *handle)
{
    unsigned size = handle->size;

    if (target_020189dc(handle, GetMpHandlePacketNumber(handle)) < size) {
        return 1;
    }
    return 0;
}

/* Simple receiver: where packet `packet` goes in the buffer, at most its
 * end. */
unsigned GetSimpleRecvOffset(MpSRHandle *handle, int packet)
{
    unsigned position;
    unsigned size;
    unsigned *smaller;

    size = handle->size;
    position = packet * handle->packetSize;
    if (size < position) {
        smaller = &size;
    } else {
        smaller = &position;
    }
    return *smaller;
}

/* IMpSRHandle's deleting destructor (vtable). */
MpSRHandle *DeleteMpSRHandle(MpSRHandle *handle)
{
    int state;
    int busy;

    handle->vtable = &gMpSRHandleVtable;
    state = handle->state;
    busy = 1;
    if (state != MP_HANDLE_REGISTERED && state != MP_HANDLE_ACTIVE) {
        busy = 0;
    }
    if (busy != 0) {
        CheckFailed(0x1E5);
    }
    OperatorDelete_02002878(handle);
    return handle;
}

/* A receiver asks for packet `packet` of the current window again: the
 * sender goes back to it (never forward) and its resend timer restarts. */
void RewindMpSendHandle(MpSendHandle *sender, unsigned packet)
{
    if (sender->base.finished != 0) {
        CheckFailed(0x284);
    }
    if (packet < sender->base.packetIndex) {
        sender->base.packetIndex = packet;
    }
    sender->retryTimer = 0;
}

/* IMpSRHandle's destructor (vtable). */
MpSRHandle *DestructMpSRHandle(MpSRHandle *handle)
{
    int state;
    int busy;

    handle->vtable = &gMpSRHandleVtable;
    state = handle->state;
    busy = 1;
    if (state != MP_HANDLE_REGISTERED && state != MP_HANDLE_ACTIVE) {
        busy = 0;
    }
    if (busy != 0) {
        CheckFailed(0x1E5);
    }
    return handle;
}

/* CSysRecvHandle: where packet `packet` goes in the encoded record (see
 * GetRecordSendOffset). */
unsigned GetRecordRecvOffset(MpSRHandle *handle, int packet)
{
    unsigned position;
    unsigned size;
    unsigned *smaller;

    size = handle->size;
    position = packet * (handle->packetSize - MP_PACKET_HEADER_SIZE);
    if (size < position) {
        smaller = &size;
    } else {
        smaller = &position;
    }
    return *smaller;
}

/* A failed check in the local wireless code: calls itself for ever, so the
 * game stops here. `line` is the line of the check in the original
 * source. */
void MpAssertFailed(int line)
{
    CheckFailed(line);
}

/* Sets the tag that identifies this transfer to both sides. The receiver
 * must not be transferring. */
void SetMpRecvTag(MpRecvHandle *receiver, unsigned tag)
{
    if (receiver->base.state == MP_HANDLE_ACTIVE) {
        CheckFailed(0x2FD);
    }
    receiver->tag = tag;
}
