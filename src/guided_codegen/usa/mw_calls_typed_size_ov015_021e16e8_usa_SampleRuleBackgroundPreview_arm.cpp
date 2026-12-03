typedef unsigned char u8;
struct Canvas {
  int data[6], x, pad, y, last;
};
struct Frame {
  int object, animation, frame;
  short x, y, w, h;
};
extern "C" {
extern u8 target_021cad24[];
void target_01ff81c4(Canvas *), target_01ff81fc(Canvas *),
    target_01ff82f0(Canvas *, int, int), target_01ff8398(Canvas *, int),
    target_0202ce24(u8 *, Canvas *, int, int, int, int, int, int, int, int),
    target_021e16e8(u8 *, u8 *, Canvas *, int, int, int, int, int),
    target_01ff8724(Canvas *, int, int);
int target_0200aa84(u8 *);
}
extern "C" {
u8 *target_02031490(u8 *), *target_0200811c(u8 *, int, int, int);
void target_01ff89bc(Canvas *, int, int, u8);
Frame *target_021e1a2c(u8 *, int);
void target_0202cf38(u8 *, Canvas *, int, int, int, int, int);
}

extern "C" void ov015_021e16e8_usa_SampleRuleBackgroundPreview(
    u8 *s, u8 *save, Canvas *c, int x, int y, int width, int height, int step) {
  if (!step)
    return;
  u8 *data = target_02031490(save);
  if (!data)
    return;
  int cx = c->x, cy = c->y;
  int w = width / step, h = height / step;
  for (int row = 0; row < h; row++) {
    for (int col = 0; col < w; col++) {
      int sx = col * step + x;
      u8 color;
      if (sx & 1)
        color = *target_0200811c(data, sx, y + row * step, 24) >> 4;
      else
        color = *target_0200811c(data, sx, y + row * step, 24) & 15;
      target_01ff89bc(c, cx + col, cy + row, color);
    }
  }
}
