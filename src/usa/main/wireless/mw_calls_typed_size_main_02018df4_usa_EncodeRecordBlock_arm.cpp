/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BuildRecordPacket main_02018df4_usa_EncodeRecordBlock
#define MpAssertFailed target_0201856c
#define GetMpHandlePacketNumber target_02018a0c
#define GetRecordSendOffset target_02018dc0
#define AppendRecordBytes target_0201c350
#define SetMpHandleProgress target_02018b30
#define MI_CpuCopy8 target_020956d8
/* NAMES END */
#include "wwdiy/multiplayer.h"
typedef unsigned char u8;
typedef unsigned U;
extern "C" {
void MpAssertFailed(int line);
U GetMpHandlePacketNumber(MpSysSendHandle *);
/* byte offset of a packet: packet * (packetSize - 2), clamped to size */
U GetRecordSendOffset(MpSysSendHandle *, U packet);
/* appends `size` bytes from `field` to `out` at `pos`; returns the new pos */
U AppendRecordBytes(MpSRMgr *manager, u8 *out, U pos, const void *field, U size);
void SetMpHandleProgress(MpSysSendHandle *, U progress), MI_CpuCopy8(const void *source, void *destination, U size);
}
/* std::min and std::max, as references like the matched code has them. */
static inline const U &smaller(const U &a, const U &b) { return a < b ? a : b; }
static inline const U &larger(const U &a, const U &b) { return a < b ? b : a; }

/* CSysSendHandle's buildPacket (vtable slot 5): encodes the record being
 * sent (kind, then the fields of its kind; byte fields at 0x08 and 0x0C are
 * the low bytes of those words) and copies the next part of the encoding
 * into `packet` after a header whose low byte is the record's sequence.
 * Returns the index of the packet in the window. */
extern "C" int BuildRecordPacket(MpSysSendHandle *sender, MpPacket *packet,
                                 U capacity) {
  MpSRHandle *base = &sender->send.base;
  if (!sender->manager || !sender->record)
    MpAssertFailed(863);
  if (base->packetIndex >= base->windowSize)
    MpAssertFailed(864);
  MpRecord *record = sender->record;
  if (sender->sequence >= 256)
    MpAssertFailed(873);
  U initialSize = base->size;
  if (initialSize <= GetRecordSendOffset(sender, GetMpHandlePacketNumber(sender)))
    MpAssertFailed(874);
  u8 encoded[MP_RECORD_SIZE];
#define APPEND(field, size) AppendRecordBytes(sender->manager, encoded, pos, field, size)
  U pos = AppendRecordBytes(sender->manager, encoded, 0, record, 1);
  switch (record->kind) {
  case 1:
    pos = APPEND(&record->u.bytes[0], 1);
    break;
  case 2:
    break;
  case MP_RECORD_PEER_STATE:
    pos = APPEND(&record->u.peer.aid, 1);
    pos = APPEND(&record->u.peer.state, 1);
    pos = APPEND(&record->u.peer.value, 2);
    break;
  case MP_RECORD_OPEN:
    pos = APPEND(&record->u.words[0], 4);
    pos = APPEND(&record->u.words[1], 1);
    break;
  case MP_RECORD_CLOSE:
    pos = APPEND(&record->u.words[0], 4);
    break;
  case MP_RECORD_CLAIM:
    pos = APPEND(&record->u.words[0], 4);
    break;
  case MP_RECORD_REJECT:
    pos = APPEND(&record->u.words[0], 4);
    break;
  case 8:
    pos = APPEND(&record->u.words[0], 4);
    pos = APPEND(&record->u.words[1], 1);
    pos = APPEND(&record->u.words[2], 4);
    break;
  case 9:
    pos = APPEND(&record->u.words[0], 4);
    pos = APPEND(&record->u.words[1], 4);
    pos = APPEND(&record->u.words[2], 1);
    break;
  case 10:
    pos = APPEND(&record->u.words[0], 4);
    pos = APPEND(&record->u.words[1], 4);
    pos = APPEND(&record->u.words[2], 1);
    break;
  default:
    MpAssertFailed(961);
    break;
  }
#undef APPEND
  U len = base->packetSize - MP_PACKET_HEADER_SIZE;
  U total = base->size;
  len = smaller(total - GetRecordSendOffset(sender, GetMpHandlePacketNumber(sender)), len);
  if (capacity < base->packetSize)
    MpAssertFailed(971);
  if (!len)
    MpAssertFailed(972);
  if (len) {
    unsigned short sequence = sender->sequence;
    packet->header &= ~255;
    packet->header |= sequence & 255;
    /* read back through a volatile: a plain read compiles differently */
    U copySize = *(volatile U *)&len;
    MI_CpuCopy8(encoded + GetRecordSendOffset(sender, GetMpHandlePacketNumber(sender)), packet->payload,
               copySize);
    if (base->packetIndex >= base->windowSize)
      MpAssertFailed(982);
    ++base->packetIndex;
    SetMpHandleProgress(
        sender, larger(GetRecordSendOffset(sender, GetMpHandlePacketNumber(sender)), U(base->progress)));
    return base->packetIndex - 1;
  }
  return base->packetIndex;
}
