/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitCanvasDisplacementField main_02015bb4_usa_InitCanvasDisplacementField
#define FreeHeapLocked target_0200274c
#define gRandom target_01ffe200
#define AllocWithFlags target_02002730
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
#define HwDivide64ThenConvert target_0208f6d8
#define MemCopy32 target_020955c4
#define MemFill32 target_02095568
#define NextMicrogameRandomValue target_01ff8024
#define LoadFile target_02001304
/* NAMES END */
struct Effect {
  int unknown;
  void *data;
  int size;
  char gap[12];
  int left, right, top, bottom, brush, angle, y0, angle2, y1, widthShift, width,
      height, stride, rows, cx, cy, scale, delta, active;
  void *work, *extra, *imageA, *imageB;
  int reserved, mode;
};
extern "C" {
void FreeHeapLocked(void *);
void *AllocWithFlags(int, int);
void MemCopy32(void *, void *, int);
void *LoadFile(int, int);
}
struct Vector {
  short x, y;
};
extern "C" {
void MemFill32(int, void *, int);
int HwDivide64ThenConvert(int, int);
extern int gRandom;
int NextMicrogameRandomValue(int *);
int RandomRangeInclusive_01ff80b4(int *, int, int);
}

/* Sets up the canvas clear in which the picture is scattered: a copy of the
 * picture, an empty image and, for a quarter of the canvas, a random distance
 * for each pixel. `mode` is the blank
 * colour (CanvasBitmap.fillColor). */
extern "C" void InitCanvasDisplacementField(Effect *s,
                                                              int mode) {
  if (s->imageA) {
    FreeHeapLocked(s->imageA);
    s->imageA = 0;
  }
  if (s->imageB) {
    FreeHeapLocked(s->imageB);
    s->imageB = 0;
  }
  if (s->work) {
    FreeHeapLocked(s->work);
    s->work = 0;
  }
  if (s->extra) {
    FreeHeapLocked(s->extra);
    s->extra = 0;
  }
  s->mode = mode;
  s->cx = (s->left + s->right) / 2;
  s->cy = (s->top + s->bottom) / 2;
  s->width = s->right - s->left;
  s->height = s->bottom - s->top;
  s->stride = (s->width & 7) + ((s->width >> 3) << 6);
  s->rows = s->height / 5;
  s->y0 = s->top;
  int b = s->cy + 1;
  int a = s->y0 + s->rows;
  if (a > b)
    a = b;
  s->y1 = a;
  s->active = 1;
  s->imageA = AllocWithFlags(s->size, 0);
  MemCopy32(s->data, s->imageA, s->size);
  s->imageB = AllocWithFlags(s->size, 0);
  MemFill32(0, s->imageB, s->size);
  s->work = AllocWithFlags((s->width / 2 + 1) * (s->height / 2 + 1) * 4, 0);
  int x;
  int denom;
  int vx;
  int vy;
  int y;
  for (y = 0; y <= s->height / 2; ++y)
    for (x = 0; x <= s->width / 2; ++x) {
      int yy;
      int xx;
      int index = y * (s->width / 2 + 1) + x;
      xx = x + 1;
      yy = y + 1;
      denom = (xx * xx + yy * yy) << 12;
      vx = HwDivide64ThenConvert(xx << 12, denom);
      vy = HwDivide64ThenConvert(yy << 12, denom);
      int type = NextMicrogameRandomValue(&gRandom) & 3;
      int hi = 16, lo = -16;
      if (type == 0) {
        hi = -8;
        lo = -64;
      } else if (type == 1) {
        hi = 64;
        lo = 8;
      }
      int shift = RandomRangeInclusive_01ff80b4(&gRandom, lo, hi);
      vx += shift;
      vy -= shift;
      vx = ((long long)vx * RandomRangeInclusive_01ff80b4(&gRandom, 2048, 16384) +
            2048) >>
           12;
      vy = ((long long)vy * RandomRangeInclusive_01ff80b4(&gRandom, 2048, 16384) +
            2048) >>
           12;
      ((Vector *)s->work)[index].x = vx < 0 ? -vx : vx;
      ((Vector *)s->work)[index].y = vy < 0 ? -vy : vy;
    }
}