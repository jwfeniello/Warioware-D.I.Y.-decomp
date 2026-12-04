typedef unsigned char u8;
extern "C" u8 *target_021a2b90;
struct Layout {
  u8 pad[256];
  u8 bytes[8];
};
static inline u8 *align4(u8 *p) {
  if ((unsigned)p & 3)
    p += (4 - (unsigned)p) & 3;
  return p;
}

extern "C" u8 *ov005_021f0a90_usa_GetTransferColumn0A90(void *, int i) {
  u8 *s = target_021a2b90;
  u8 *p = 0;
  p = ((Layout *)p)->bytes;
  int count = *(int *)(s + 5760);
  unsigned off = (unsigned)p * count + i * 640;
  u8 *r = off + (s + 35968);
  return r;
}