
typedef unsigned char u8;
struct Preview {
  int type;
  u8 *data;
  unsigned size;
  u8 pad[28];
};
extern "C" {
extern struct GraphicsContext {
  u8 *data;
} target_021cb850;
extern int target_021a2bcc, target_021a2c8c, target_021a2c88;
int target_02031458(u8 *, int, int), target_02030fec(u8 *, int),
    target_0200aa84(u8 *);
u8 *target_02002730(int, int), *target_02031498(u8 *, int, int, int);
void target_01ff81c4(Preview *), target_02035d60(Preview *, int),
    target_01ff81fc(Preview *), target_01ff8ab0(u8 *, u8 *),
    target_01ff8bc4(Preview *, u8 *), target_0200274c(u8 *),
    target_020086d8(int, u8 *, int, unsigned);
void target_0200f274(u8 *, int);
union Point {
  struct {
    int x, y;
  };
  int xy[2];
};
extern Point target_02202600[];
}
struct PreviewButton {
  u8 pad[0xc8];
  u8 icon[0xa8];
};
extern "C" void ov017_021ec238_usa_RenderGraphicsSelectionFrames(u8 *editor) {
  u8 *ctx = (u8 *)&target_021cb850;
  target_0200f274(editor + 0x38, 7);
  Point p = {target_02202600[35].x, target_02202600[35].y - 112};
  *(Point *)(editor + 0xec) = p;
  int count =
      target_02031458(*(u8 **)ctx, target_021a2bcc, *(int *)(editor + 0x1cdbc));
  int type = target_02030fec(*(u8 **)ctx, target_021a2bcc);
  Preview preview;
  target_01ff81c4(&preview);
  target_02035d60(&preview, type);
  for (int i = 0; i < count; ++i) {
    unsigned short tile =
        target_0200aa84(((PreviewButton *)(editor + 0x18a18))[i].icon);
    if (target_021a2c8c == *(int *)(editor + 0x1cdbc) && target_021a2c88 == i) {
      u8 *data =
          target_02002730(*(int *)(editor + target_021a2c88 * 256 +
                                   *(int *)(editor + 0x1dd40) * 128 + 0x1ce48),
                          0);
      target_01ff8ab0(editor + 0x1ce40 + target_021a2c88 * 256 +
                          *(int *)(editor + 0x1dd40) * 128,
                      data);
      target_01ff8bc4(&preview, data);
      target_0200274c(data);
    } else
      target_01ff8bc4(&preview, target_02031498(*(u8 **)ctx, target_021a2bcc,
                                                *(int *)(editor + 0x1cdbc), i));
    target_020086d8(24, preview.data, tile * 128, preview.size);
  }
  target_01ff81fc(&preview);
}
