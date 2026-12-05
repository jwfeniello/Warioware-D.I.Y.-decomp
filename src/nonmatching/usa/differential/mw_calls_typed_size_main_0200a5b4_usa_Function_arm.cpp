typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef signed char s8;
typedef int s32;
typedef unsigned int u32;

#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define U16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))

extern "C" int target_02009ee8(u8 *);
extern "C" int target_02088d2c(u8 *, u8 *);
extern "C" int target_02089b5c(u32 *, int, int, void *, void *, int, int);
extern "C" u8 target_021a0b70[];

// Adds the object's palette/priority offsets (+0x9c, +0x9e) to one OAM entry.
#define ADJUST(self, e)                                                        \
  do {                                                                         \
    u32 w = (e)[1];                                                            \
    w = (w & ~0x3ffu) | (((U16(self, 0x9c) & 0x3ff) + (w & 0x3ff)) & 0x3ff);   \
    (e)[1] = w;                                                                \
    w = (w & ~0xc00u) |                                                        \
        (((((U16(self, 0x9c) >> 10) & 3) + ((w >> 10) & 3)) & 3) << 10);       \
    (e)[1] = w;                                                                \
    w = (w & ~0xf000u) |                                                       \
        (((((U16(self, 0x9c) >> 12) & 0xf) + ((w >> 12) & 0xf)) & 0xf) << 12); \
    (e)[1] = w;                                                                \
    u32 v = (e)[0];                                                            \
    v = (v & ~0xc0000000u) | (((U16(self, 0x9e) & 3) + (v >> 30)) << 30);     \
    (e)[0] = v;                                                                \
    v = (v & ~0xc00u) |                                                        \
        (((((U16(self, 0x9e) >> 2) & 3) + ((v >> 10) & 3)) & 3) << 10);        \
    (e)[0] = v;                                                                \
  } while (0)

extern "C" int main_0200a5b4_usa_Function(u8 *self, u32 flags, u32 *buf) {
  int h = I32(self, 0x1c);
  if (h != 0 && S16(self, 0x78) < 0)
    return 0;
  if (h == 0 && S16(self, 0) < 0)
    return 0;
  int off = ((flags & 0x10) == 0 ? 1 : 0) * 0x1c;
  int r6 = target_02009ee8(self);
  if (self[0x17] & 1) {
    int x = I32(self, 4);
    if (!(x > -0x80000 && x < 0x180000))
      return 0;
    int y = I32(self, 8);
    if (!(y > -0x20000 && y < 0xe0000))
      return 0;
    int m = target_02088d2c(target_021a0b70 + off, self + 0x8c);
    int n = target_02089b5c(buf, 0x80, r6, self + 0x7c, self + 4, m,
                            (self[0x17] >> 1) & 1);
    if (n == 0xffff)
      return 0;
    for (int i = n - 1; i >= 0; i--) {
      u32 *e = buf + i * 2;
      ADJUST(self, e);
    }
    return n;
  } else {
    int x = I32(self, 4);
    if (!(x > -0x80000 && x < 0x180000))
      return 0;
    int vec[2];
    vec[0] = I32(self, 4);
    vec[1] = 0;
    int n = target_02089b5c(buf, 0x80, r6, 0, vec, 0, 0);
    if (n == 0xffff)
      return 0;
    for (int i = n - 1; i >= 0; i--) {
      u32 *e = buf + i * 2;
      int v = (I32(self, 8) >> 12) + (s8)(e[0] & 0xff);
      if (v > -0x40 && v < 0xc0) {
        ADJUST(self, e);
        e[0] = (e[0] & ~0xffu) | (v & 0xff);
      }
    }
    return n;
  }
}
