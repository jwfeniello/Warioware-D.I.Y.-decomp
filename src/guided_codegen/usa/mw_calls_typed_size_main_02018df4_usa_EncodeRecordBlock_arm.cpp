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
void target_0201856c(int);
U target_02018a0c(Pool *), target_02018dc0(Pool *, U),
    target_0201c350(void *, u8 *, U, const void *, U);
void target_02018b30(Pool *, U), target_020956d8(void *, void *, U);
}
static inline const U &smaller(const U &a, const U &b) { return a < b ? a : b; }
static inline const U &larger(const U &a, const U &b) { return a < b ? b : a; }

extern "C" int main_02018df4_usa_EncodeRecordBlock(Pool *s, Packet *out,
                                                   U capacity) {
  if (!s->writer || !s->record)
    target_0201856c(863);
  if (s->count >= s->capacity)
    target_0201856c(864);
  u8 *record = s->record;
  if (s->tag >= 256)
    target_0201856c(873);
  U initialSize = s->size;
  if (initialSize <= target_02018dc0(s, target_02018a0c(s)))
    target_0201856c(874);
  u8 temp[24];
  U pos = target_0201c350(s->writer, temp, 0, record, 1);
  switch (*record) {
  case 1:
    pos = target_0201c350(s->writer, temp, pos, record + 4, 1);
    break;
  case 2:
    break;
  case 3:
    pos = target_0201c350(s->writer, temp, pos, record + 4, 1);
    pos = target_0201c350(s->writer, temp, pos, record + 5, 1);
    pos = target_0201c350(s->writer, temp, pos, record + 6, 2);
    break;
  case 4:
    pos = target_0201c350(s->writer, temp, pos, record + 4, 4);
    pos = target_0201c350(s->writer, temp, pos, record + 8, 1);
    break;
  case 5:
    pos = target_0201c350(s->writer, temp, pos, record + 4, 4);
    break;
  case 6:
    pos = target_0201c350(s->writer, temp, pos, record + 4, 4);
    break;
  case 7:
    pos = target_0201c350(s->writer, temp, pos, record + 4, 4);
    break;
  case 8:
    pos = target_0201c350(s->writer, temp, pos, record + 4, 4);
    pos = target_0201c350(s->writer, temp, pos, record + 8, 1);
    pos = target_0201c350(s->writer, temp, pos, record + 12, 4);
    break;
  case 9:
    pos = target_0201c350(s->writer, temp, pos, record + 4, 4);
    pos = target_0201c350(s->writer, temp, pos, record + 8, 4);
    pos = target_0201c350(s->writer, temp, pos, record + 12, 1);
    break;
  case 10:
    pos = target_0201c350(s->writer, temp, pos, record + 4, 4);
    pos = target_0201c350(s->writer, temp, pos, record + 8, 4);
    pos = target_0201c350(s->writer, temp, pos, record + 12, 1);
    break;
  default:
    target_0201856c(961);
    break;
  }
  U len = s->block - 2;
  U total = s->size;
  len = smaller(total - target_02018dc0(s, target_02018a0c(s)), len);
  if (capacity < s->block)
    target_0201856c(971);
  if (!len)
    target_0201856c(972);
  if (len) {
    unsigned short tag = s->tag;
    out->header &= ~255;
    out->header |= tag & 255;
    U copySize = *(volatile U *)&len;
    target_020956d8(temp + target_02018dc0(s, target_02018a0c(s)), out->payload,
                    copySize);
    if (s->count >= s->capacity)
      target_0201856c(982);
    ++s->count;
    target_02018b30(
        s, larger(target_02018dc0(s, target_02018a0c(s)), U(s->limit)));
    return s->count - 1;
  }
  return s->count;
}
