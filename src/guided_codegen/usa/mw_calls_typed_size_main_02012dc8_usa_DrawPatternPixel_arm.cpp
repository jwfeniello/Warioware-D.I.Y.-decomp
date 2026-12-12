/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawPatternPixel main_02012dc8_usa_DrawPatternPixel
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

extern "C" void DrawPatternPixel(Canvas *c, int x, int y) {
  Brush *p = c->brush;
  if (!p || !c->brush->pixels)
    return;
  u8 *pixels = c->brush->pixels;
  unsigned w = c->brush->width;
  unsigned col = (x + c->x) % w;
  unsigned row = (y + c->y) % c->brush->height;
  int ink = (pixels + col)[w * row];
  if (ink)
    SetCanvasPixel(c, x, y, ink);
}
