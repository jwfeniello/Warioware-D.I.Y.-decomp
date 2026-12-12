/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SampleRuleBackgroundPreview ov015_021e16e8_usa_SampleRuleBackgroundPreview
#define GetTiledPixelAddress_0200811c target_0200811c
#define GetOffset100 target_02031490
#define SetCanvasPixel target_01ff89bc
#define gSaveManagerHigh target_021cad24
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define InitCanvasSurface target_01ff82f0
#define FillCanvas target_01ff8398
#define DrawScaledObjectFrame target_0202ce24
#define CopyCanvasToVram target_01ff8724
#define GetSpriteTileNumber target_0200aa84
#define GetRuleFrameEntry target_021e1a2c
#define CopyObjectFrameTilesToCanvas target_0202cf38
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
    target_021e16e8(u8 *, u8 *, Canvas *, int, int, int, int, int),
    CopyCanvasToVram(Canvas *, int, int);
int GetSpriteTileNumber(u8 *);
}
extern "C" {
u8 *GetOffset100(u8 *), *GetTiledPixelAddress_0200811c(u8 *, int, int, int);
void SetCanvasPixel(Canvas *, int, int, u8);
Frame *GetRuleFrameEntry(u8 *, int);
void CopyObjectFrameTilesToCanvas(u8 *, Canvas *, int, int, int, int, int);
}

extern "C" void SampleRuleBackgroundPreview(
    u8 *s, u8 *save, Canvas *c, int x, int y, int width, int height, int step) {
  if (!step)
    return;
  u8 *data = GetOffset100(save);
  if (!data)
    return;
  int cx = c->x, cy = c->y;
  int w = width / step, h = height / step;
  for (int row = 0; row < h; row++) {
    for (int col = 0; col < w; col++) {
      int sx = col * step + x;
      u8 color;
      if (sx & 1)
        color = *GetTiledPixelAddress_0200811c(data, sx, y + row * step, 24) >> 4;
      else
        color = *GetTiledPixelAddress_0200811c(data, sx, y + row * step, 24) & 15;
      SetCanvasPixel(c, cx + col, cy + row, color);
    }
  }
}
