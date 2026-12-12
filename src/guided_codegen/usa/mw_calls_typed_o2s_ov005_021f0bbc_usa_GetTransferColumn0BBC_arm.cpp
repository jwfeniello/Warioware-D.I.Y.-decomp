/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTransferColumn0BBC ov005_021f0bbc_usa_GetTransferColumn0BBC
/* NAMES END */
typedef unsigned char u8;
extern "C" u8 *target_021a2b90;
struct Layout {
  u8 pad[920];
  u8 bytes[8];
};
static inline u8 *align4(u8 *p) {
  if ((unsigned)p & 3)
    p += (4 - (unsigned)p) & 3;
  return p;
}
struct Store {
  u8 reserved[5760];
  int count;
  u8 rest[30204];
  u8 data[1];
};

extern "C" u8 *GetTransferColumn0BBC(void *, int i) {
  u8 *s = target_021a2b90;
  u8 *p = 0;
  p = ((Layout *)p)->bytes;
  int count = ((Store *)s)->count;
  int off = (unsigned)p * count + i * 3;
  u8 *r = &((Store *)s)->data[(unsigned)p * count + i * 3];
  return r;
}
