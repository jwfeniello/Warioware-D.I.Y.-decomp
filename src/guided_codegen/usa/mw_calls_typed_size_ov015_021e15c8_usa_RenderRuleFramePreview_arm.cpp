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

extern "C" void ov015_021e15c8_usa_RenderRuleFramePreview(u8 *s, u8 *image,
                                                          Frame *f) {
  int x = (64 - f->w) / 4, y = (64 - f->h) / 4;
  Canvas canvas;
  target_01ff81c4(&canvas);
  target_01ff82f0(&canvas, 4, 4);
  target_01ff8398(&canvas, 0);
  canvas.x = x;
  canvas.y = y;
  if (f->object >= 0)
    target_0202ce24(*(u8 **)(target_021cad24 + 0xb2c), &canvas, f->object,
                    f->animation, f->frame, f->x, f->y, f->w, f->h, 2);
  else
    target_021e16e8(s, *(u8 **)(target_021cad24 + 0xb2c), &canvas, f->x, f->y,
                    f->w, f->h, 2);
  target_01ff8724(&canvas, 24, target_0200aa84(image) << 7);
  target_01ff81fc(&canvas);
}
