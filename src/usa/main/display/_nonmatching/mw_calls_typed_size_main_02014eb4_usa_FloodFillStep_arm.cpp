/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FloodFillStep main_02014eb4_usa_FloodFillStep
#define FreeHeapLocked target_0200274c
#define GetCanvasPixelAddress target_02012d44
/* NAMES END */
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define U16(p, o) (*(u16 *)((u8 *)(p) + (o)))

struct Pt {
  s16 x;
  s16 y;
};

#define CUR(s) (*(Pt **)((s) + 0x64))
#define NEXT(s) (*(Pt **)((s) + 0x68))
#define VIS(s) (*(u8 **)((s) + 0x6c))

extern "C" u8 *GetCanvasPixelAddress(u8 *, int, int);
extern "C" void FreeHeapLocked(void *);

/* One frame of the graphics editor's fill tool: the fill spreads from the points
 * of the last frame to the neighbours that have the colour clicked on (0x74),
 * painting the pen colour or the brush's pattern. Returns 1 when nothing is
 * left, after freeing its buffers: the points (0x64, 0x68) and the map of pixels
 * visited (0x6C). */
extern "C" int FloodFillStep(u8 *self) {
  if (VIS(self) == 0)
    return 1;
  if (CUR(self) == 0)
    return 1;
  if (NEXT(self) == 0)
    return 1;
  int n;
  Pt *nx = NEXT(self);
  for (n = 0; n < 0x4000; n++) {
    Pt *c = CUR(self);
    c[n].x = nx[n].x;
    c[n].y = nx[n].y;
    nx = NEXT(self);
    if (nx[n].x == -1 && nx[n].y == -1)
      break;
  }
  nx[0].x = -1;
  NEXT(self)[0].y = -1;
  int w = 0;
  for (int i = 0; i < n; i++) {
    int x = CUR(self)[i].x;
    int y = CUR(self)[i].y;
    if (x == -1 && y == -1)
      break;
    if (x < I32(self, 0x18) || x >= I32(self, 0x1c) || y < I32(self, 0x20) ||
        y >= I32(self, 0x24))
      continue;
    u8 *px = GetCanvasPixelAddress(self, x, y);
    int found = 0;
    int col = I32(self, 0x78);
    int plain = 1;
    u8 *pat = *(u8 **)(self + 0x28);
    u8 *data = *(u8 **)(pat + 4);
    if (data != 0) {
      plain = 0;
      u32 pw = U16(pat, 8);
      u32 mx = (u32)(x + I32(self, 0x18)) % pw;
      u32 my = (u32)(y + I32(self, 0x20)) % U16(pat, 10);
      col = data[pw * my + mx];
    }
    u8 *v = VIS(self) + x + y * I32(self, 0xc) * 8;
    if (*v != 0)
      continue;
    *v = 1;
    if (U16(self, 0x14) == 0) {
      if (x & 1) {
        u8 b = *px;
        if (I32(self, 0x74) == (b >> 4)) {
          if (plain || col)
            *px = (b & 0xf) + (col << 4);
          found = 1;
        }
      } else {
        u8 b = *px;
        if ((b & 0xf) == I32(self, 0x74)) {
          if (plain || col)
            *px = (b & 0xf0) + col;
          found = 1;
        }
      }
    } else {
      u8 b = *px;
      if (b == I32(self, 0x74)) {
        if (plain || col)
          *px = col;
        found = 1;
      }
    }
    if (!found)
      continue;
    if (self[0x7c] != 0) {
      NEXT(self)[w].x = x + 1;
      NEXT(self)[w].y = y;
      NEXT(self)[w + 1].x = x - 1;
      NEXT(self)[w + 1].y = y;
      CUR(self)[n].x = x;
      CUR(self)[n].y = y + 1;
      CUR(self)[n + 1].x = x;
      CUR(self)[n + 1].y = y - 1;
    } else {
      CUR(self)[n].x = x + 1;
      CUR(self)[n].y = y;
      CUR(self)[n + 1].x = x - 1;
      CUR(self)[n + 1].y = y;
      NEXT(self)[w].x = x;
      NEXT(self)[w].y = y + 1;
      NEXT(self)[w + 1].x = x;
      NEXT(self)[w + 1].y = y - 1;
    }
    n += 2;
    w += 2;
    NEXT(self)[w].x = -1;
    NEXT(self)[w].y = -1;
  }
  if (NEXT(self)[0].x == -1 && NEXT(self)[0].y == -1) {
    if (VIS(self) != 0) {
      FreeHeapLocked(VIS(self));
      VIS(self) = 0;
    }
    if (*(void **)(self + 0x70) != 0) {
      FreeHeapLocked(*(void **)(self + 0x70));
      *(void **)(self + 0x70) = 0;
    }
    if (CUR(self) != 0) {
      FreeHeapLocked(CUR(self));
      CUR(self) = 0;
    }
    if (NEXT(self) != 0) {
      FreeHeapLocked(NEXT(self));
      NEXT(self) = 0;
    }
    return 1;
  }
  return 0;
}
