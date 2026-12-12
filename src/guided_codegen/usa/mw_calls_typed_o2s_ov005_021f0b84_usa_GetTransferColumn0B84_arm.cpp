/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTransferColumn0B84 ov005_021f0b84_usa_GetTransferColumn0B84
/* NAMES END */
typedef unsigned char u8;
extern "C" u8 *target_021a2b90;
struct Layout {
  u8 pad[917];
  u8 bytes[8];
};
static inline u8 *align4(u8 *p) {
  if ((unsigned)p & 3)
    p += (4 - (unsigned)p) & 3;
  return p;
}

extern "C" u8 *GetTransferColumn0B84(void *, int i) {
  u8 *s = target_021a2b90;
  u8 *p = 0;
  p = ((Layout *)p)->bytes;
  int count = *(int *)(s + 5760);
  unsigned off = (unsigned)p * count + i * 3;
  u8 *r = off + (s + 35968);
  return r;
}
