/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTransferColumn0AC8 ov005_021f0ac8_usa_GetTransferColumn0AC8
/* NAMES END */
typedef unsigned char u8;
struct ColumnLayout {
  u8 prefix[896];
  u8 column[1];
};
struct Store {
  u8 reserved[3200];
  u8 head[2560];
  int count;
  u8 rest[30204];
  u8 data[1];
};
extern "C" Store *target_021a2b90;

extern "C" u8 *GetTransferColumn0AC8(void *, int i) {
  Store *s = target_021a2b90;
  ColumnLayout *z = 0;
  unsigned off = (unsigned)z->column;
  off *= s->count;
  off += i * 16;
  u8 *r = s->head;
  r += 32768;
  r += off;
  r += i * 16;
  if ((unsigned)r & 3)
    r += (4 - (unsigned)r) & 3;
  return r;
}
