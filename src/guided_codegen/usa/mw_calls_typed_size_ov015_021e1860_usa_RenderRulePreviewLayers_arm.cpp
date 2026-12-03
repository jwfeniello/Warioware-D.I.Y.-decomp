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
struct Layer {
  int object, animation, frame;
  short x, y;
};
struct Row {
  u8 prefix[24];
  Layer layer;
};

extern "C" void ov015_021e1860_usa_RenderRulePreviewLayers(u8 *s, int slot) {
  Frame *f = target_021e1a2c(s, slot);
  if (f) {
    int i;
    int w = f->w, h = f->h;
    Canvas c;
    target_01ff81c4(&c);
    target_01ff82f0(&c, w / 8, h / 8);
    target_01ff8398(&c, 0);
    u8 **owner = (u8 **)(target_021cad24 + 0xb2c);
    target_0202ce24(*owner, &c, f->object, f->animation, f->frame, f->x, f->y,
                    f->w, f->h, 1);
    for (i = 0; i < 9; i++) {
      Row *row = (Row *)((u8 *)f + i * 16);
      if (row->layer.object >= 0)
        target_0202cf38(*owner, &c, row->layer.object, row->layer.animation,
                        row->layer.frame, row->layer.x, row->layer.y);
    }
    target_01ff81fc(&c);
  }
}
