/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReceiveRecordPacket main_02019254_usa_DecodeRecordBlock
#define MpAssertFailed target_0201856c
#define GetRecordRecvOffset target_0201966c
#define CopyBoundedBytes target_02018578
#define SetMpHandleProgress target_02018b30
#define GetMpHandlePacketNumber target_02018a0c
#define ResetMpHandle target_020186dc
#define SetMpRecvTag target_02018c00
#define IsExpectedPacket target_02018ba0
#define GetEncodedRecordSize target_0201bebc
#define CopyChannelRecord target_020196a0
#define MI_CpuCopy8 target_020956d8
/* NAMES END */
#include "wwdiy/multiplayer.h"
typedef unsigned char u8;
typedef unsigned U;
extern "C" {
void ResetMpHandle(MpSysRecvHandle *), SetMpRecvTag(MpSysRecvHandle *, U tag),
    MpAssertFailed(int line), SetMpHandleProgress(MpSysRecvHandle *, U progress);
/* byte offset of a packet: packet * (packetSize - 2), clamped to size */
U IsExpectedPacket(MpSysRecvHandle *, U packet), GetRecordRecvOffset(MpSysRecvHandle *, U packet),
    GetMpHandlePacketNumber(MpSysRecvHandle *), CopyBoundedBytes(u8 *, U, U, u8 *, U),
    GetEncodedRecordSize(MpSRMgr *, u8 *);
void CopyChannelRecord(u8 *, u8 *), MI_CpuCopy8(const void *source, void *destination, U size);
}
/* std::min, as a reference like the matched code has it. */
static inline const U &smaller(const U &a, const U &b) { return a < b ? a : b; }

/* CSysRecvHandle's receive function (vtable slot 4). A packet with a new
 * sequence in its header resets the handle. The expected packet's payload
 * is added to the encoded record in `data`; the first byte (the kind) gives
 * the full encoded size. Once all of it has arrived, the record is decoded
 * field by field (the reverse of EncodeRecordBlock) and the decoded record
 * replaces the encoded bytes, and lastSequence is set. */
extern "C" void ReceiveRecordPacket(MpSysRecvHandle *receiver, MpPacket *packet,
                                  U length, U id) {
  MpSRHandle *base = &receiver->recv.base;
  U sequence = packet->header & 255;
  if (sequence != receiver->sequence) {
    ResetMpHandle(receiver);
  }
  receiver->sequence = sequence;
  SetMpRecvTag(receiver, sequence);
  if (!IsExpectedPacket(receiver, id))
    return;
  if (!base->size)
    base->size = MP_RECORD_SIZE;
  U offset = GetRecordRecvOffset(receiver, base->windowSize * base->window + id);
  U amount = smaller(length, U(base->packetSize)) - MP_PACKET_HEADER_SIZE;
  amount = smaller(base->size - offset, amount);
  if (!amount)
    MpAssertFailed(1060);
  MI_CpuCopy8(packet->payload, receiver->data + offset, amount);
  if (base->packetIndex >= base->windowSize)
    MpAssertFailed(1068);
  ++base->packetIndex;
  SetMpHandleProgress(receiver, GetRecordRecvOffset(receiver, GetMpHandlePacketNumber(receiver)));
  if (offset < 1 && base->progress >= 1) {
    /* the first packet: the kind byte gives the encoded size */
    u8 head[MP_RECORD_SIZE];
    CopyBoundedBytes(receiver->data, MP_RECORD_SIZE, 0, head, 1);
    base->size = GetEncodedRecordSize(receiver->manager, head);
    SetMpHandleProgress(receiver, GetRecordRecvOffset(receiver, GetMpHandlePacketNumber(receiver)));
  }
  if (base->progress == base->size) {
    receiver->lastSequence = receiver->sequence;
    u8 record[MP_RECORD_SIZE]; /* an MpRecord */
#define READ(offset, size) CopyBoundedBytes(receiver->data, MP_RECORD_SIZE, pos, record + (offset), size)
    U pos = CopyBoundedBytes(receiver->data, MP_RECORD_SIZE, 0, record, 1);
    switch (record[0]) {
    case 1:
      pos = READ(4, 1);
      break;
    case 2:
      break;
    case MP_RECORD_PEER_STATE:
      pos = READ(4, 1);
      pos = READ(5, 1);
      pos = READ(6, 2);
      break;
    case MP_RECORD_OPEN:
      pos = READ(4, 4);
      pos = READ(8, 1);
      break;
    case MP_RECORD_CLOSE:
      pos = READ(4, 4);
      break;
    case MP_RECORD_CLAIM:
      pos = READ(4, 4);
      break;
    case MP_RECORD_REJECT:
      pos = READ(4, 4);
      break;
    case 8:
      pos = READ(4, 4);
      pos = READ(8, 1);
      pos = READ(12, 4);
      break;
    case 9:
      pos = READ(4, 4);
      pos = READ(8, 4);
      pos = READ(12, 1);
      break;
    case 10:
      pos = READ(4, 4);
      pos = READ(8, 4);
      pos = READ(12, 1);
      break;
    default:
      MpAssertFailed(1192);
      break;
    }
#undef READ
    CopyChannelRecord(receiver->data, record);
  }
}
