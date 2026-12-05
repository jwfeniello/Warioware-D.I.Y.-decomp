typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;

#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define U16(p, o) (*(u16 *)((u8 *)(p) + (o)))

extern "C" int target_022063dc(void);
extern "C" u16 *target_02005950(void *, int);
extern "C" int target_020b3f68(int, int);
extern "C" int target_020313b4(int);
extern "C" void target_021e93b8(int *, int, int);
extern "C" void target_0200e560(void *, int, int);
extern "C" void target_0200ef78(void *, void *);
extern "C" void target_0200f084(void *, int, int, int, int);
extern "C" void target_021e9ab0(u8 *);
extern "C" void target_0208e930(void *, int);
extern "C" u8 target_020c97d8[];
extern "C" u8 target_021cad24[];

#define CUR(self) I32(self, 0x2b768)
#define ORDER(self) ((s8 *)((self) + 0x2b74d))
#define ENTRY(self, id) ((self) + 0x21828 + (id) * 0x170)

extern "C" void ov019_021f125c_usa_Function(u8 *self, u8 *p) {
  if (target_022063dc() != 0)
    return;
  if (((p[0x21] >> 6) & 1) == 0)
    return;
  if (CUR(self) != p[0xbc])
    return;
  int kind = p[0x1e];
  s16 p54 = S16(p, 0x54);
  s16 p14 = S16(p, 0x14);
  u16 ax = target_02005950(target_020c97d8, kind)[0];
  s16 p56 = S16(p, 0x56);
  s16 p16 = S16(p, 0x16);
  u16 ay = target_02005950(target_020c97d8, kind)[1];
  s16 dx = ax - (p14 + p54);
  int t = target_020b3f68(dx * 11, 5);
  s16 dy = ay - (p16 + p56);
  int x = target_020b3f68((t - dy) * 0x37, 0x92);
  int n = target_020313b4(I32(target_021cad24, 0xb2c));
  s16 base = S16(ENTRY(self, CUR(self)), 0x14);
  int half = (15 - n) / 2;
  target_021e93b8(&x, half * 11 + 0x33 - base,
                  ((n + 15) / 2 - 1) * 11 + 0x3b - base);
  int xv = x;
  int yv = target_020b3f68(-xv * 5, 11);
  target_0200e560(ENTRY(self, CUR(self)), (s16)xv, (s16)yv);
  target_0200ef78(self + 0x22db8, ENTRY(self, CUR(self)));

  s8 *order = ORDER(self);
  int before;
  for (before = 0; before < n; before++) {
    if (CUR(self) == order[before])
      break;
  }
  int i, j;
  for (i = 0; i < n - 1; i++) {
    for (j = n - 1; j > i; j--) {
      s8 a = order[j];
      s8 b = order[j - 1];
      u8 *ea = ENTRY(self, a);
      u8 *eb = ENTRY(self, b);
      if (S16(ea, 0x14) + S16(ea, 0x38) < S16(eb, 0x14) + S16(eb, 0x38)) {
        order[j] = b;
        order[j - 1] = a;
      }
    }
  }
  for (i = 0; i < 15; i++)
    self[0x21840 + i * 0x170] = 15;
  for (i = 0; i < n; i++)
    self[0x21840 + order[i] * 0x170] = i;
  int after;
  for (after = 0; after < n; after++) {
    if (CUR(self) == order[after])
      break;
  }
  if (before == after)
    return;
  for (j = 0; j < n; j++) {
    int id = order[j];
    if (j == after)
      continue;
    int off = id * 0x170;
    u8 *e = self + 0x21828 + off;
    int slot = j + half;
    U16(e, 0x164) = (U16(e, 0x164) & ~0xf000) | 0x2000;
    target_0200f084(e, (s16)(slot * 11 + 0x36), (s16)(0x87 - slot * 5), 8, 4);
    if (before == after)
      continue;
    int d = j - after;
    s16 yx = d + 0x5d;
    s16 yy = 0x4a - (d + 1) * 14;
    target_0200f084(self + 0x24870 + off, yx, yy, 8, 4);
    target_0200f084(self + 0x232e0 + off, yx, yy, 8, 4);
    target_0200f084(self + 0x25e00 + off, (s16)(yx - 0x2e), yy, 8, 4);
  }
  target_021e9ab0(self);
  target_0208e930(self + 0x29d8, 0xd6);
}
