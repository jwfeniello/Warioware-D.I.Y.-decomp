/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyTiledPixelRegion_02015f54 main_02015f54_usa_Function
#define GetTiledPixelAddress target_02012d9c
#define MemCopy32 target_020955c4
#define MemFill32 target_02095568
/* NAMES END */
typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))

extern "C" u8 *GetTiledPixelAddress(int, int, int, int);
extern "C" void MemCopy32(int, int, int);
extern "C" void MemFill32(u32, int, int);

static inline int FX_MUL(int a, int b) {
  return (int)(((long long)a * b + 0x800) >> 12);
}

struct Vec16 {
  s16 x, y;
};

extern "C" int CopyTiledPixelRegion_02015f54(u8 *s) {
  u8 done;
  int half;
  int w;
  w = I32(s, 0xc); half = I32(s, 0x40) >> 1; done = 0;
  u8 *p0 = GetTiledPixelAddress(I32(s, 0x6c), I32(s, 0x18), I32(s, 0x30), w);
  u8 *p3 = GetTiledPixelAddress(I32(s, 0x6c), I32(s, 0x1c) - 1,
                           (I32(s, 0x24) - 1) - (I32(s, 0x30) - I32(s, 0x20)), w);
  int y = I32(s, 0x30);
  int dy = y - I32(s, 0x54);
  int my = (I32(s, 0x24) - 1) - (y - I32(s, 0x20));
  int t = (I32(s, 0x60) << 10) * 3;
  while (y < I32(s, 0x38)) {
    int base = -dy * (half + 1);
    u8 *p1 = p0 + I32(s, 0x48) - 0x39;
    u8 *p2 = p3 - (I32(s, 0x48) - 0x39);
    int mx = I32(s, 0x1c) - 1;
    int dx = I32(s, 0x18) - I32(s, 0x50);
    int x = I32(s, 0x18);
    if (x <= I32(s, 0x50)) {
      while (x <= I32(s, 0x50)) {
        int r2 = FX_MUL(t, t) + ((dx + 1) * (dx + 1) + (dy + 1) * (dy + 1));
        int ox = FX_MUL(((Vec16 *)I32(s, 0x64))[base - dx].x, r2);
        int oy = FX_MUL(((Vec16 *)I32(s, 0x64))[base - dx].y, r2);
        int sx = x - (ox >> 12);
        int sy = y - (oy >> 12);
        if (sx >= I32(s, 0x18) && sx < I32(s, 0x1c) && sy >= I32(s, 0x20) &&
            sy < I32(s, 0x24)) {
          int ax = mx + (ox >> 12);
          int ay = my + (oy >> 12);
          *GetTiledPixelAddress(I32(s, 0x70), sx, sy, w) = *p0;
          *GetTiledPixelAddress(I32(s, 0x70), ax, sy, w) = *p1;
          *GetTiledPixelAddress(I32(s, 0x70), sx, ay, w) = *p2;
          *GetTiledPixelAddress(I32(s, 0x70), ax, ay, w) = *p3;
        }
        p0++;
        p1--;
        p2++;
        p3--;

        if ((x & 7) == 7) {
          p0 += 0x38;
          p1 -= 0x38;
          p2 += 0x38;
          p3 -= 0x38;
        }
        x++; mx--;
        dx++;
      }
    }
    int st = I32(s, 0x48);
    int adj = -(st / 2 - 1);
    if ((y & 7) == 7)
      adj += 0x38 - (I32(s, 0x18) << 4);
    else
      adj += st - 8;
    y++;
    p0 -= adj;
    p3 += adj;
    my--;
    dy++;
  }
  int end = I32(s, 0x38); if (end >= I32(s, 0x54) + 1) { done = 1; I32(s, 0x30) = I32(s, 0x20); } else I32(s, 0x30) = end;
  int lim = I32(s, 0x54) + 1;
  int v = I32(s, 0x30) + I32(s, 0x4c);
  if (v > lim)
    v = lim;
  I32(s, 0x38) = v;
  if (done) {
    MemCopy32(I32(s, 0x70), I32(s, 4), I32(s, 8));
    u32 c = I32(s, 0x78);
    MemFill32(c | ((c << 24) | (c << 16) | (c << 8)), I32(s, 0x70),
                    I32(s, 8));
    I32(s, 0x60)++;
  }
  return (u32)I32(s, 0x60) > 0x3c;
}
