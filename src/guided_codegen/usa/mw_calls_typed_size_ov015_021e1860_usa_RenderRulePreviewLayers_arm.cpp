/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RenderRulePreviewLayers ov015_021e1860_usa_RenderRulePreviewLayers
#define gSaveManagerHigh target_021cad24
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define InitCanvasSurface target_01ff82f0
#define FillCanvas target_01ff8398
#define DrawScaledObjectFrame target_0202ce24
#define GetRuleFrameEntry target_021e1a2c
#define CopyObjectFrameTilesToCanvas target_0202cf38
#define SampleRuleBackgroundPreview target_021e16e8
#define CopyCanvasToVram target_01ff8724
#define GetSpriteTileNumber target_0200aa84
#define GetOffset100 target_02031490
#define GetTiledPixelAddress_0200811c target_0200811c
#define SetCanvasPixel target_01ff89bc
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
extern "C" {
u8 *GetOffset100(u8 *), *GetTiledPixelAddress_0200811c(u8 *, int, int, int);
void SetCanvasPixel(Canvas *, int, int, u8);
Frame *GetRuleFrameEntry(u8 *, int);
void CopyObjectFrameTilesToCanvas(u8 *, Canvas *, int, int, int, int, int);
}
struct Layer {
  int object, animation, frame;
  short x, y;
};
struct Row {
  u8 prefix[24];
  Layer layer;
};

extern "C" void RenderRulePreviewLayers(u8 *s, int slot) {
  Frame *f = GetRuleFrameEntry(s, slot);
  if (f) {
    int i;
    int w = f->w, h = f->h;
    Canvas c;
    ConstructImageBuffer(&c);
    InitCanvasSurface(&c, w / 8, h / 8);
    FillCanvas(&c, 0);
    u8 **owner = (u8 **)(gSaveManagerHigh + 0xb2c);
    DrawScaledObjectFrame(*owner, &c, f->object, f->animation, f->frame, f->x, f->y,
                    f->w, f->h, 1);
    for (i = 0; i < 9; i++) {
      Row *row = (Row *)((u8 *)f + i * 16);
      if (row->layer.object >= 0)
        CopyObjectFrameTilesToCanvas(*owner, &c, row->layer.object, row->layer.animation,
                        row->layer.frame, row->layer.x, row->layer.y);
    }
    DestructImageBuffer(&c);
  }
}
