/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RenderGraphicsSelectionFrames ov017_021ec238_usa_RenderGraphicsSelectionFrames
#define WritePackedTileRegion target_01ff8bc4
#define GetObjectAnimationByte16 target_02031458
#define GetObjectAnimationByte target_02030fec
#define GetSpriteTileNumber target_0200aa84
#define AllocWithFlags target_02002730
#define GetObjectFrameTiles_02031498 target_02031498
#define ConstructImageBuffer target_01ff81c4
#define InitFramePreviewCanvas target_02035d60
#define DestructImageBuffer target_01ff81fc
#define ReadPackedTileRegion target_01ff8ab0
#define FreeHeapLocked target_0200274c
#define FlushCopyGraphicsTiles target_020086d8
#define RestartControlAnimation target_0200f274
/* NAMES END */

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
int GetObjectAnimationByte16(u8 *, int, int), GetObjectAnimationByte(u8 *, int),
    GetSpriteTileNumber(u8 *);
u8 *AllocWithFlags(int, int), *GetObjectFrameTiles_02031498(u8 *, int, int, int);
void ConstructImageBuffer(Preview *), InitFramePreviewCanvas(Preview *, int),
    DestructImageBuffer(Preview *), ReadPackedTileRegion(u8 *, u8 *),
    WritePackedTileRegion(Preview *, u8 *), FreeHeapLocked(u8 *),
    FlushCopyGraphicsTiles(int, u8 *, int, unsigned);
void RestartControlAnimation(u8 *, int);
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
extern "C" void RenderGraphicsSelectionFrames(u8 *editor) {
  u8 *ctx = (u8 *)&target_021cb850;
  RestartControlAnimation(editor + 0x38, 7);
  Point p = {target_02202600[35].x, target_02202600[35].y - 112};
  *(Point *)(editor + 0xec) = p;
  int count =
      GetObjectAnimationByte16(*(u8 **)ctx, target_021a2bcc, *(int *)(editor + 0x1cdbc));
  int type = GetObjectAnimationByte(*(u8 **)ctx, target_021a2bcc);
  Preview preview;
  ConstructImageBuffer(&preview);
  InitFramePreviewCanvas(&preview, type);
  for (int i = 0; i < count; ++i) {
    unsigned short tile =
        GetSpriteTileNumber(((PreviewButton *)(editor + 0x18a18))[i].icon);
    if (target_021a2c8c == *(int *)(editor + 0x1cdbc) && target_021a2c88 == i) {
      u8 *data =
          AllocWithFlags(*(int *)(editor + target_021a2c88 * 256 +
                                   *(int *)(editor + 0x1dd40) * 128 + 0x1ce48),
                          0);
      ReadPackedTileRegion(editor + 0x1ce40 + target_021a2c88 * 256 +
                          *(int *)(editor + 0x1dd40) * 128,
                      data);
      WritePackedTileRegion(&preview, data);
      FreeHeapLocked(data);
    } else
      WritePackedTileRegion(&preview, GetObjectFrameTiles_02031498(*(u8 **)ctx, target_021a2bcc,
                                                *(int *)(editor + 0x1cdbc), i));
    FlushCopyGraphicsTiles(24, preview.data, tile * 128, preview.size);
  }
  DestructImageBuffer(&preview);
}
