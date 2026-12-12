/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitCanvasEffectBuffers main_020152f8_usa_InitCanvasEffectBuffers
#define FreeHeapLocked target_0200274c
#define AllocWithFlags target_02002730
#define MemCopy32 target_020955c4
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

extern "C" void InitCanvasEffectBuffers(Effect *s, int mode,
                                                          int resource) {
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
  int rows = 2200 / s->width;
  s->rows = rows > 1 ? rows : 1;
  if (s->rows > s->height)
    s->rows = s->height >> 1;
  s->y1 = s->cy + 1;
  s->y0 = s->top >= s->y1 - s->rows ? s->top : s->y1 - s->rows;
  s->active = 1;
  s->delta = ((s->width << 12) / 16) / 180;
  s->scale = 4096;
  s->angle = (s->height / s->rows + 1) * 12867 / 90;
  s->angle2 = s->angle;
  switch (s->width) {
  case 16:
    s->widthShift = 4;
    break;
  case 32:
    s->widthShift = 5;
    break;
  case 48:
    s->widthShift = 6;
    break;
  case 64:
    s->widthShift = 6;
    break;
  case 192:
    s->widthShift = 8;
    break;
  }
  s->imageA = AllocWithFlags(s->size, 0);
  MemCopy32(s->data, s->imageA, s->size);
  s->imageB = AllocWithFlags(s->size, 0);
  MemCopy32(s->data, s->imageB, s->size);
  s->work = LoadFile(resource, 0);
}
