typedef unsigned char u8;
struct Brush {
  u8 *mask;
  u8 *pixels;
  unsigned short width, height;
};
struct Canvas {
  char pad[40];
  Brush *brush;
};
extern "C" int target_01ff8a38(Canvas *, int, int);

extern "C" void main_0201318c_usa_SampleCanvasBrush(Canvas *c, int x, int y,
                                                    u8 *out) {
  if (!c->brush)
    return;
  x -= (unsigned)c->brush->width >> 1;
  y -= (unsigned)c->brush->height >> 1;
  for (int j = 0; j < c->brush->height; ++j)
    for (int i = 0; i < c->brush->width; ++i) {
      int pixel = target_01ff8a38(c, x + i, y + j);
      (out + i)[j * c->brush->width] = pixel;
    }
}
