/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawCanvasSpinEffectBand main_0201567c_usa_Function
#define Get8bppTiledPixelAddress target_02012d9c
#define FX_SinCosTable_ target_020ba9c0
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;
typedef long long s64;

#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))

extern "C" u8 *Get8bppTiledPixelAddress(int, int, int, int);
extern "C" s16 FX_SinCosTable_[];

/* 20.12 fixed-point multiplication, rounded. */
static inline s32 fxmul(s32 a, s32 b) { return (s32)(((s64)a * b + 0x800) >> 12); }

/* The spinning canvas clear of the graphics editor: draws this frame's band of
 * rows, and the rows opposite it, from the copy of the picture turned by an angle
 * that falls with the distance from the centre. What comes from outside the
 * picture is blank. Returns 1 when the band was the last, and moves on to the
 * next. */
extern "C" int DrawCanvasSpinEffectBand(u8 *self, int scale, int step) {
  int ctx = I32(self, 0xc);
  u8 fill = (u8)I32(self, 0x78);
  int halfW = I32(self, 0x40) >> 1;
  int halfH = I32(self, 0x44) >> 1;
  int ret = 0;
  s32 *table = (s32 *)I32(self, 0x64);
  u8 *p0 = Get8bppTiledPixelAddress(I32(self, 0x70), I32(self, 0x18), I32(self, 0x30), ctx);
  u8 *p1 = Get8bppTiledPixelAddress(I32(self, 0x70), I32(self, 0x1c) - 1,
                           (I32(self, 0x24) - 1) - (I32(self, 0x30) - I32(self, 0x20)), ctx);
  int row = I32(self, 0x30);
  int t = row - I32(self, 0x54) - 1;
  int yacc = t * step;
  int tidx = -t * 0x61;
  for (; row < I32(self, 0x38); row++) {
    int w = I32(self, 0x48);
    int col = I32(self, 0x18);
    u8 *p2 = p0 + w - 0x39;
    u8 *p3 = p1 - (w - 0x39);
    yacc += step;
    int colrel = col - I32(self, 0x50);
    int xacc = (colrel - 1) * step;
    tidx -= 0x61;
    for (; col <= I32(self, 0x50); col++) {
      xacc += step;
      int v = 0x1000 - (table[tidx - colrel] >> I32(self, 0x3c));
      s32 sq = fxmul(v, v);
      s32 s = fxmul(scale, sq);
      u32 h = (u32)(((s64)s * 0x28BE60DB9391LL) >> 32) + 0x800;
      int idx = ((u16)(h >> 12)) >> 4;
      s32 a = FX_SinCosTable_[idx * 2];
      s32 b = FX_SinCosTable_[idx * 2 + 1];
      s32 xb = fxmul(xacc, b);
      s32 xa = fxmul(xacc, a);
      s32 ya = fxmul(yacc, a);
      s32 yb = fxmul(yacc, b);
      int x1 = (xb - ya) >> 12;
      int x2 = (-(xb + ya)) >> 12;
      int y1 = (xa + yb) >> 12;
      int y2 = (yb - xa) >> 12;
      if (x1 < -halfW || x1 >= halfW || y1 < -halfH || y1 >= halfH) {
        *p0 = fill;
        *p1 = fill;
      } else {
        *p0 = *Get8bppTiledPixelAddress(I32(self, 0x6c), I32(self, 0x50) + x1, I32(self, 0x54) + y1, ctx);
        *p1 = *Get8bppTiledPixelAddress(I32(self, 0x6c), I32(self, 0x50) - 1 - x1, I32(self, 0x54) - 1 - y1,
                               ctx);
      }
      if (x2 < -halfW || x2 >= halfW || y2 < -halfH || y2 >= halfH) {
        *p2 = fill;
        *p3 = fill;
      } else {
        *p2 = *Get8bppTiledPixelAddress(I32(self, 0x6c), I32(self, 0x50) + x2, I32(self, 0x54) + y2, ctx);
        *p3 = *Get8bppTiledPixelAddress(I32(self, 0x6c), I32(self, 0x50) - 1 - x2, I32(self, 0x54) - 1 - y2,
                               ctx);
      }
      p0++;
      p2--;
      p3++;
      p1--;
      colrel++;
      if ((col & 7) == 7) {
        p0 += 0x38;
        p2 -= 0x38;
        p3 += 0x38;
        p1 -= 0x38;
      }
    }
    int w2 = I32(self, 0x48);
    int adj = (row & 7) == 7 ? 0x38 - I32(self, 0x18) * 16 : w2 - 8;
    adj += -(w2 / 2 - 1);
    p0 -= adj;
    p1 += adj;
  }
  if (I32(self, 0x30) > I32(self, 0x20)) {
    I32(self, 0x38) = I32(self, 0x30);
  } else {
    ret = 1;
    I32(self, 0x38) = I32(self, 0x54) + 1;
  }
  int lo = I32(self, 0x20);
  int m = I32(self, 0x38) - I32(self, 0x4c);
  if (lo < m)
    lo = m;
  I32(self, 0x30) = lo;
  return ret;
}
