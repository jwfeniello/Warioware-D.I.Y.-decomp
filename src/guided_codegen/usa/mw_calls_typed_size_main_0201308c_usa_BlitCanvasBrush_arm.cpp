/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BlitCanvasBrush main_0201308c_usa_BlitCanvasBrush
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

extern "C" void BlitCanvasBrush(Canvas *c, int x, int y) {
  Brush *p = c->brush;
  if (!p)
    return;
  x -= (unsigned)p->width >> 1;
  y -= (unsigned)p->height >> 1;
  u8 *pixels = p->pixels;
  if (!pixels)
    return;
  if (!p->mask) {
    for (int j = 0; j < c->brush->height; ++j)
      for (int i = 0; i < c->brush->width; ++i) {
        int color = *pixels++;
        if (color)
          SetCanvasPixel(c, x + i, y + j, color);
      }
  } else {
    for (int j = 0; j < c->brush->height; ++j)
      for (int i = 0; i < c->brush->width; ++i) {
        if (!(c->brush->mask + i)[j * c->brush->width])
          continue;
        int color = *pixels++;
        if (color)
          SetCanvasPixel(c, x + i, y + j, color);
      }
  }
}
