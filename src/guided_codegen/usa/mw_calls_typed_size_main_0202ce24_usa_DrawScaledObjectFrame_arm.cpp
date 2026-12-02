typedef unsigned char u8;
struct Canvas {
  u8 pad[24];
  int x, unused, y;
};
extern "C" {
int target_02030964(u8 *, int), target_02030fec(u8 *, int),
    target_0202ccb8(u8 *, int, int, int);
u8 *target_02031498(u8 *, int, int, int);
void target_01ff89bc(Canvas *, int, int, int);
}

extern "C" void main_0202ce24_usa_DrawScaledObjectFrame(u8 *game, Canvas *dst,
                                                        int obj, int anim,
                                                        int frame, int left,
                                                        int top, int width,
                                                        int height, int scale) {
  if (!target_02030964(game, obj) || !scale)
    return;
  u8 *pixels = target_02031498(game, obj, anim, frame);
  if (!pixels)
    return;
  int size = target_02030fec(game, obj);
  int x = dst->x, y = dst->y;
  int w = width / scale, h = height / scale;
  int row = 0;
  int stride = ((size + 1) * 16) / 8;
  for (; row < h; row++)
    for (int col = 0; col < w; col++) {
      int pixel = target_0202ccb8(pixels, left + col * scale, top + row * scale,
                                  stride);
      target_01ff89bc(dst, x + col, y + row, pixel);
    }
}
