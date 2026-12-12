/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RenderRuleFramePreview ov015_021e15c8_usa_RenderRuleFramePreview
#define gSaveManagerHigh target_021cad24
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define InitCanvasSurface target_01ff82f0
#define FillCanvas target_01ff8398
#define DrawScaledObjectFrame target_0202ce24
#define SampleRuleBackgroundPreview target_021e16e8
#define CopyCanvasToVram target_01ff8724
#define GetSpriteTileNumber target_0200aa84
/* NAMES END */
typedef unsigned char u8;
struct Canvas {
  int data[6], x, pad, y, last;
};
struct Frame {
  int object, animation, frame;
  short x, y, w, h;
};
extern "C" {
extern u8 gSaveManagerHigh[];
void ConstructImageBuffer(Canvas *), DestructImageBuffer(Canvas *),
    InitCanvasSurface(Canvas *, int, int), FillCanvas(Canvas *, int),
    DrawScaledObjectFrame(u8 *, Canvas *, int, int, int, int, int, int, int, int),
    SampleRuleBackgroundPreview(u8 *, u8 *, Canvas *, int, int, int, int, int),
    CopyCanvasToVram(Canvas *, int, int);
int GetSpriteTileNumber(u8 *);
}

extern "C" void RenderRuleFramePreview(u8 *s, u8 *image,
                                                          Frame *f) {
  int x = (64 - f->w) / 4, y = (64 - f->h) / 4;
  Canvas canvas;
  ConstructImageBuffer(&canvas);
  InitCanvasSurface(&canvas, 4, 4);
  FillCanvas(&canvas, 0);
  canvas.x = x;
  canvas.y = y;
  if (f->object >= 0)
    DrawScaledObjectFrame(*(u8 **)(gSaveManagerHigh + 0xb2c), &canvas, f->object,
                    f->animation, f->frame, f->x, f->y, f->w, f->h, 2);
  else
    SampleRuleBackgroundPreview(s, *(u8 **)(gSaveManagerHigh + 0xb2c), &canvas, f->x, f->y,
                    f->w, f->h, 2);
  CopyCanvasToVram(&canvas, 24, GetSpriteTileNumber(image) << 7);
  DestructImageBuffer(&canvas);
}
