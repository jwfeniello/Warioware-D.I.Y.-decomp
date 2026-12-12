/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshObjectSlotIcons ov017_021fdf0c_usa_RefreshObjectSlotIcons
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define InitCanvasSurface target_01ff82f0
#define FillBufferRange target_01ff8398
#define DrawObjectSlotIconToCanvas target_0202cce8
#define DrawGlyphWithDefault target_01ff8724
#define IsObjectSlotUsed target_02030964
#define FindObjectSlotIndex target_02030f50
#define GetSpriteTileNumber target_0200aa84
/* NAMES END */
typedef unsigned char u8;
struct Widget {
  u8 pad[200], image[156];
  unsigned short low : 12, palette : 4;
  u8 unused[6];
  short layer;
  u8 tail[2];
};
extern "C" {
extern u8 target_021cad24[];
extern int target_021a2c64;
void ConstructImageBuffer(void *), DestructImageBuffer(void *),
    InitCanvasSurface(void *, int, int), FillBufferRange(void *, int),
    DrawObjectSlotIconToCanvas(u8 *, void *, int, int), DrawGlyphWithDefault(void *, int, int);
int IsObjectSlotUsed(u8 *, int), FindObjectSlotIndex(u8 *, int),
    GetSpriteTileNumber(void *);
}
extern "C" u8 *target_021cb850;

extern "C" {
extern unsigned char target_021cad24[], target_021a2d24[];
}

extern "C" void RefreshObjectSlotIcons(u8 *scene) {
  int canvas[10];
  ConstructImageBuffer(canvas);
  InitCanvasSurface(canvas, 4, 4);
  FillBufferRange(canvas, 0);
  for (int i = 0; i < 15; i++) {
    if (IsObjectSlotUsed((*(unsigned char **)(target_021a2d24 + 0x28b2c)), i)) {
      u8 *save = (*(unsigned char **)(target_021a2d24 + 0x28b2c));
      DrawObjectSlotIconToCanvas(save, canvas, i, FindObjectSlotIndex(save, i));
      Widget *w = &((Widget *)(scene + 0x6840))[i];
      DrawGlyphWithDefault(canvas, w->layer | 8, GetSpriteTileNumber(w->image) << 7);
      u8 selected = i == target_021a2c64 ? 1 : 0;
      w->palette = selected;
    }
  }
  DestructImageBuffer(canvas);
}
