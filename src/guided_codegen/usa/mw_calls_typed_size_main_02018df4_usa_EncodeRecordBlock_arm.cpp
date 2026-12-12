/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EncodeRecordBlock main_02018df4_usa_EncodeRecordBlock
#define AppendRecordBytes target_0201c350
#define MemCopyWrapper target_0201856c
#define GetIndexedBlockAddress target_02018a0c
#define GetEncodeChunkSize target_02018dc0
#define SetBlockSizeClamped target_02018b30
#define MemCopyAsm target_020956d8
/* NAMES END */
typedef unsigned char u8;
typedef unsigned U;
struct Packet {
  unsigned short header;
  u8 payload[1];
};
struct Pool {
  U pad[2], size, limit, block, count, other, capacity, gap[9];
  void *writer;
  u8 *record;
  U tag;
};
extern "C" {
void MemCopyWrapper(int);
U GetIndexedBlockAddress(Pool *), GetEncodeChunkSize(Pool *, U),
    AppendRecordBytes(void *, u8 *, U, const void *, U);
void SetBlockSizeClamped(Pool *, U), MemCopyAsm(void *, void *, U);
}
static inline const U &smaller(const U &a, const U &b) { return a < b ? a : b; }
static inline const U &larger(const U &a, const U &b) { return a < b ? b : a; }

extern "C" int EncodeRecordBlock(Pool *s, Packet *out,
                                                   U capacity) {
  if (!s->writer || !s->record)
    MemCopyWrapper(863);
  if (s->count >= s->capacity)
    MemCopyWrapper(864);
  u8 *record = s->record;
  if (s->tag >= 256)
    MemCopyWrapper(873);
  U initialSize = s->size;
  if (initialSize <= GetEncodeChunkSize(s, GetIndexedBlockAddress(s)))
    MemCopyWrapper(874);
  u8 temp[24];
  U pos = AppendRecordBytes(s->writer, temp, 0, record, 1);
  switch (*record) {
  case 1:
    pos = AppendRecordBytes(s->writer, temp, pos, record + 4, 1);
    break;
  case 2:
    break;
  case 3:
    pos = AppendRecordBytes(s->writer, temp, pos, record + 4, 1);
    pos = AppendRecordBytes(s->writer, temp, pos, record + 5, 1);
    pos = AppendRecordBytes(s->writer, temp, pos, record + 6, 2);
    break;
  case 4:
    pos = AppendRecordBytes(s->writer, temp, pos, record + 4, 4);
    pos = AppendRecordBytes(s->writer, temp, pos, record + 8, 1);
    break;
  case 5:
    pos = AppendRecordBytes(s->writer, temp, pos, record + 4, 4);
    break;
  case 6:
    pos = AppendRecordBytes(s->writer, temp, pos, record + 4, 4);
    break;
  case 7:
    pos = AppendRecordBytes(s->writer, temp, pos, record + 4, 4);
    break;
  case 8:
    pos = AppendRecordBytes(s->writer, temp, pos, record + 4, 4);
    pos = AppendRecordBytes(s->writer, temp, pos, record + 8, 1);
    pos = AppendRecordBytes(s->writer, temp, pos, record + 12, 4);
    break;
  case 9:
    pos = AppendRecordBytes(s->writer, temp, pos, record + 4, 4);
    pos = AppendRecordBytes(s->writer, temp, pos, record + 8, 4);
    pos = AppendRecordBytes(s->writer, temp, pos, record + 12, 1);
    break;
  case 10:
    pos = AppendRecordBytes(s->writer, temp, pos, record + 4, 4);
    pos = AppendRecordBytes(s->writer, temp, pos, record + 8, 4);
    pos = AppendRecordBytes(s->writer, temp, pos, record + 12, 1);
    break;
  default:
    MemCopyWrapper(961);
    break;
  }
  U len = s->block - 2;
  U total = s->size;
  len = smaller(total - GetEncodeChunkSize(s, GetIndexedBlockAddress(s)), len);
  if (capacity < s->block)
    MemCopyWrapper(971);
  if (!len)
    MemCopyWrapper(972);
  if (len) {
    unsigned short tag = s->tag;
    out->header &= ~255;
    out->header |= tag & 255;
    U copySize = *(volatile U *)&len;
    MemCopyAsm(temp + GetEncodeChunkSize(s, GetIndexedBlockAddress(s)), out->payload,
                    copySize);
    if (s->count >= s->capacity)
      MemCopyWrapper(982);
    ++s->count;
    SetBlockSizeClamped(
        s, larger(GetEncodeChunkSize(s, GetIndexedBlockAddress(s)), U(s->limit)));
    return s->count - 1;
  }
  return s->count;
}
