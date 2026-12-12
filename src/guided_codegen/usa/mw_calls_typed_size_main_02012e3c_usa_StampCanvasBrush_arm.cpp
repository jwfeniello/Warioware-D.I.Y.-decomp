/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StampCanvasBrush main_02012e3c_usa_StampCanvasBrush
#define SetCanvasPixel target_01ff89bc
/* NAMES END */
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
extern "C" void SetCanvasPixel(Canvas *, int, int, int);

extern "C" void StampCanvasBrush(Canvas *c, int x, int y,
                                                   int color) {
  if (!c->brush)
    return;
  x -= (unsigned)c->brush->width >> 1;
  y -= (unsigned)c->brush->height >> 1;
  for (int j = 0; j < c->brush->height; ++j)
    for (int i = 0; i < c->brush->width; ++i) {
      Brush *p = c->brush;
      if (c->brush->mask && !(c->brush->mask + i)[j * c->brush->width])
        continue;
      u8 *pixels = p->pixels;
      if (!pixels) {
        SetCanvasPixel(c, x + i, y + j, color);
        continue;
      }
      int cy = y + j;
      unsigned w = p->width;
      int cx = x + i;
      unsigned ox = c->x;
      unsigned col = (cx + ox) % w;
      unsigned row = (cy + c->y) % p->height;
      int ink = (pixels + col)[w * row];
      if (ink)
        SetCanvasPixel(c, cx, cy, ink);
    }
}
