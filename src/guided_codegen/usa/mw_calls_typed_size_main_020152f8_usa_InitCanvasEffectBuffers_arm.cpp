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
void target_0200274c(void *);
void *target_02002730(int, int);
void target_020955c4(void *, void *, int);
void *target_02001304(int, int);
}

extern "C" void main_020152f8_usa_InitCanvasEffectBuffers(Effect *s, int mode,
                                                          int resource) {
  if (s->imageA) {
    target_0200274c(s->imageA);
    s->imageA = 0;
  }
  if (s->imageB) {
    target_0200274c(s->imageB);
    s->imageB = 0;
  }
  if (s->work) {
    target_0200274c(s->work);
    s->work = 0;
  }
  if (s->extra) {
    target_0200274c(s->extra);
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
  s->imageA = target_02002730(s->size, 0);
  target_020955c4(s->data, s->imageA, s->size);
  s->imageB = target_02002730(s->size, 0);
  target_020955c4(s->data, s->imageB, s->size);
  s->work = target_02001304(resource, 0);
}
