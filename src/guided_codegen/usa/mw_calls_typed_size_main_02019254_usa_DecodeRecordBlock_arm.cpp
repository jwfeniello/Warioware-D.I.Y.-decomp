/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DecodeRecordBlock main_02019254_usa_DecodeRecordBlock
#define CopyBoundedBytes target_02018578
#define MemCopyWrapper target_0201856c
#define GetDecodeChunkSize target_0201966c
#define SetBlockSizeClamped target_02018b30
#define GetIndexedBlockAddress target_02018a0c
#define ResetChannelRequest target_020186dc
#define SetRecordBlockField30 target_02018c00
#define IsBlockReadComplete target_02018ba0
#define GetEncodedRecordSize target_0201bebc
#define CopyChannelRecord target_020196a0
#define MemCopyAsm target_020956d8
/* NAMES END */
typedef unsigned char u8;
typedef unsigned U;
struct Packet {
  unsigned short header;
  u8 payload[1];
};
struct Decoder {
  U pad[2], size, used, block, count, group, capacity, gap[6];
  void *reader;
  u8 data[24];
  U tag, completed;
};
extern "C" {
void ResetChannelRequest(Decoder *), SetRecordBlockField30(Decoder *, U),
    MemCopyWrapper(int), SetBlockSizeClamped(Decoder *, U);
U IsBlockReadComplete(Decoder *, U), GetDecodeChunkSize(Decoder *, U),
    GetIndexedBlockAddress(Decoder *), CopyBoundedBytes(u8 *, U, U, u8 *, U),
    GetEncodedRecordSize(void *, u8 *);
void CopyChannelRecord(u8 *, u8 *), MemCopyAsm(void *, void *, U);
}
static inline const U &smaller(const U &a, const U &b) { return a < b ? a : b; }

extern "C" void DecodeRecordBlock(Decoder *s, Packet *packet,
                                                    U length, U id) {
  U tag = packet->header & 255;
  if (tag != s->tag) {
    ResetChannelRequest(s);
  }
  s->tag = tag;
  SetRecordBlockField30(s, tag);
  if (!IsBlockReadComplete(s, id))
    return;
  if (!s->size)
    s->size = 24;
  U offset = GetDecodeChunkSize(s, s->capacity * s->group + id);
  U amount = smaller(length, U(s->block)) - 2;
  amount = smaller(s->size - offset, amount);
  if (!amount)
    MemCopyWrapper(1060);
  MemCopyAsm(packet->payload, s->data + offset, amount);
  if (s->count >= s->capacity)
    MemCopyWrapper(1068);
  ++s->count;
  SetBlockSizeClamped(s, GetDecodeChunkSize(s, GetIndexedBlockAddress(s)));
  if (offset < 1 && s->used >= 1) {
    u8 head[24];
    CopyBoundedBytes(s->data, 24, 0, head, 1);
    s->size = GetEncodedRecordSize(s->reader, head);
    SetBlockSizeClamped(s, GetDecodeChunkSize(s, GetIndexedBlockAddress(s)));
  }
  if (s->used == s->size) {
    s->completed = s->tag;
    u8 record[24];
    U pos = CopyBoundedBytes(s->data, 24, 0, record, 1);
    switch (record[0]) {
    case 1:
      pos = CopyBoundedBytes(s->data, 24, pos, record + 4, 1);
      break;
    case 2:
      break;
    case 3:
      pos = CopyBoundedBytes(s->data, 24, pos, record + 4, 1);
      pos = CopyBoundedBytes(s->data, 24, pos, record + 5, 1);
      pos = CopyBoundedBytes(s->data, 24, pos, record + 6, 2);
      break;
    case 4:
      pos = CopyBoundedBytes(s->data, 24, pos, record + 4, 4);
      pos = CopyBoundedBytes(s->data, 24, pos, record + 8, 1);
      break;
    case 5:
      pos = CopyBoundedBytes(s->data, 24, pos, record + 4, 4);
      break;
    case 6:
      pos = CopyBoundedBytes(s->data, 24, pos, record + 4, 4);
      break;
    case 7:
      pos = CopyBoundedBytes(s->data, 24, pos, record + 4, 4);
      break;
    case 8:
      pos = CopyBoundedBytes(s->data, 24, pos, record + 4, 4);
      pos = CopyBoundedBytes(s->data, 24, pos, record + 8, 1);
      pos = CopyBoundedBytes(s->data, 24, pos, record + 12, 4);
      break;
    case 9:
      pos = CopyBoundedBytes(s->data, 24, pos, record + 4, 4);
      pos = CopyBoundedBytes(s->data, 24, pos, record + 8, 4);
      pos = CopyBoundedBytes(s->data, 24, pos, record + 12, 1);
      break;
    case 10:
      pos = CopyBoundedBytes(s->data, 24, pos, record + 4, 4);
      pos = CopyBoundedBytes(s->data, 24, pos, record + 8, 4);
      pos = CopyBoundedBytes(s->data, 24, pos, record + 12, 1);
      break;
    default:
      MemCopyWrapper(1192);
      break;
    }
    CopyChannelRecord(s->data, record);
  }
}
