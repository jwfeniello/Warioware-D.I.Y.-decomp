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
void target_020186dc(Decoder *), target_02018c00(Decoder *, U),
    target_0201856c(int), target_02018b30(Decoder *, U);
U target_02018ba0(Decoder *, U), target_0201966c(Decoder *, U),
    target_02018a0c(Decoder *), target_02018578(u8 *, U, U, u8 *, U),
    target_0201bebc(void *, u8 *);
void target_020196a0(u8 *, u8 *), target_020956d8(void *, void *, U);
}
static inline const U &smaller(const U &a, const U &b) { return a < b ? a : b; }

extern "C" void main_02019254_usa_DecodeRecordBlock(Decoder *s, Packet *packet,
                                                    U length, U id) {
  U tag = packet->header & 255;
  if (tag != s->tag) {
    target_020186dc(s);
  }
  s->tag = tag;
  target_02018c00(s, tag);
  if (!target_02018ba0(s, id))
    return;
  if (!s->size)
    s->size = 24;
  U offset = target_0201966c(s, s->capacity * s->group + id);
  U amount = smaller(length, U(s->block)) - 2;
  amount = smaller(s->size - offset, amount);
  if (!amount)
    target_0201856c(1060);
  target_020956d8(packet->payload, s->data + offset, amount);
  if (s->count >= s->capacity)
    target_0201856c(1068);
  ++s->count;
  target_02018b30(s, target_0201966c(s, target_02018a0c(s)));
  if (offset < 1 && s->used >= 1) {
    u8 head[24];
    target_02018578(s->data, 24, 0, head, 1);
    s->size = target_0201bebc(s->reader, head);
    target_02018b30(s, target_0201966c(s, target_02018a0c(s)));
  }
  if (s->used == s->size) {
    s->completed = s->tag;
    u8 record[24];
    U pos = target_02018578(s->data, 24, 0, record, 1);
    switch (record[0]) {
    case 1:
      pos = target_02018578(s->data, 24, pos, record + 4, 1);
      break;
    case 2:
      break;
    case 3:
      pos = target_02018578(s->data, 24, pos, record + 4, 1);
      pos = target_02018578(s->data, 24, pos, record + 5, 1);
      pos = target_02018578(s->data, 24, pos, record + 6, 2);
      break;
    case 4:
      pos = target_02018578(s->data, 24, pos, record + 4, 4);
      pos = target_02018578(s->data, 24, pos, record + 8, 1);
      break;
    case 5:
      pos = target_02018578(s->data, 24, pos, record + 4, 4);
      break;
    case 6:
      pos = target_02018578(s->data, 24, pos, record + 4, 4);
      break;
    case 7:
      pos = target_02018578(s->data, 24, pos, record + 4, 4);
      break;
    case 8:
      pos = target_02018578(s->data, 24, pos, record + 4, 4);
      pos = target_02018578(s->data, 24, pos, record + 8, 1);
      pos = target_02018578(s->data, 24, pos, record + 12, 4);
      break;
    case 9:
      pos = target_02018578(s->data, 24, pos, record + 4, 4);
      pos = target_02018578(s->data, 24, pos, record + 8, 4);
      pos = target_02018578(s->data, 24, pos, record + 12, 1);
      break;
    case 10:
      pos = target_02018578(s->data, 24, pos, record + 4, 4);
      pos = target_02018578(s->data, 24, pos, record + 8, 4);
      pos = target_02018578(s->data, 24, pos, record + 12, 1);
      break;
    default:
      target_0201856c(1192);
      break;
    }
    target_020196a0(s->data, record);
  }
}
