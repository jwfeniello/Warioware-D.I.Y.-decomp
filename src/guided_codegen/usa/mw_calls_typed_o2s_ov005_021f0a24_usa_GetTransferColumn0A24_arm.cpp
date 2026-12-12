/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTransferColumn0A24 ov005_021f0a24_usa_GetTransferColumn0A24
/* NAMES END */
typedef unsigned char u8;
extern "C" u8 *target_021a2b90;
struct Layout {
  u8 pad[277];
  u8 bytes[8];
};
static inline u8 *align4(u8 *p) {
  if ((unsigned)p & 3)
    p += (4 - (unsigned)p) & 3;
  return p;
}

extern "C" u8 *GetTransferColumn0A24(void *, int i) {
  u8 *s = target_021a2b90;
  u8 *p = 0;
  p = ((Layout *)p)->bytes;
  int count = *(int *)(s + 5576);
  unsigned off = (unsigned)p * count + i * 3;
  u8 *r = off + (s + 7768);
  return r;
}
