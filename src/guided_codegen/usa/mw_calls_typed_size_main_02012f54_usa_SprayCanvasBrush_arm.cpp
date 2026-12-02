typedef unsigned char u8;
struct Brush {
  u8 *mask;
  u8 *pixels;
  unsigned short width, height;
};
struct Canvas {
  char pad[24];
  unsigned x, other, y, more;
  Brush *brush;
};
extern "C" void target_01ff89bc(Canvas *, int, int, int);
extern "C" {
extern int target_01ffe200;
int target_01ff8090(int *, int, int);
}

extern "C" void main_02012f54_usa_SprayCanvasBrush(Canvas *c, int x, int y,
                                                   int color) {
  if (!c->brush)
    return;
  x -= (unsigned)c->brush->width >> 1;
  y -= (unsigned)c->brush->height >> 1;
  for (int j = 0; j < c->brush->height; ++j)
    for (int i = 0; i < c->brush->width; ++i) {
      Brush *p = c->brush;
      if (p->mask && !(p->mask + i)[j * p->width])
        continue;
      if (target_01ff8090(&target_01ffe200, 0, 15))
        continue;
      u8 *pixels = c->brush->pixels;
      if (!pixels) {
        target_01ff89bc(c, x + i, y + j, color);
        continue;
      }
      int cx = x + i, cy = y + j;
      unsigned w = c->brush->width;
      unsigned col = (cx + c->x) % w;
      unsigned row = (cy + c->y) % c->brush->height;
      int ink = (pixels + col)[w * row];
      if (ink)
        target_01ff89bc(c, cx, cy, ink);
    }
}
