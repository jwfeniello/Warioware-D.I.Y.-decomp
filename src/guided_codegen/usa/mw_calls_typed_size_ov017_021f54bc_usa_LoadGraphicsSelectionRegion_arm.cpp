/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadGraphicsSelectionRegion ov017_021f54bc_usa_LoadGraphicsSelectionRegion
#define LoadTwoResources target_0200136c
#define FreeHeapLocked target_0200274c
#define ClearAndInitRecord_0202e7c0 target_0202e7c0
#define LoadFile target_02001304
#define LoadAndValidateSaveRecord target_0202d79c
#define ReleaseImageBuffer target_01ff8364
#define ConstructImageBuffer target_01ff81c4
#define InitCanvasSurface target_01ff82f0
#define WritePackedTileRegion target_01ff8bc4
#define CopyCanvasLayerBuffer target_02012c1c
#define CopySurfacePixelRegion target_01ff84c8
#define DestructImageBuffer target_01ff81fc
#define AllocWithFlags target_02002730
/* NAMES END */

typedef unsigned char u8;
struct Surface {
  unsigned words[10];
};
extern "C" {
extern int target_021a2c88, target_021a2bc0, target_021a2bc4, target_021a2b8c,
    target_021a2c84;
extern u8 target_02205520[];
void LoadTwoResources(u8 *), FreeHeapLocked(u8 *), ClearAndInitRecord_0202e7c0(u8 *),
    LoadFile(u8 *, u8 *), LoadAndValidateSaveRecord(u8 *, int, int),
    ReleaseImageBuffer(u8 *), ConstructImageBuffer(Surface *),
    InitCanvasSurface(Surface *, int, int), WritePackedTileRegion(Surface *, u8 *),
    CopyCanvasLayerBuffer(u8 *, u8 *),
    CopySurfacePixelRegion(u8 *, int, int, int, int, Surface *, int, int),
    DestructImageBuffer(Surface *);
u8 *AllocWithFlags(int, int);
}
extern "C" void LoadGraphicsSelectionRegion(u8 *editor,
                                                               u8 *source) {
  LoadTwoResources(target_02205520);
  if (*(u8 **)(editor + 0x23e58)) {
    FreeHeapLocked(*(u8 **)(editor + 0x23e58));
    *(u8 **)(editor + 0x23e58) = 0;
  }
  *(u8 **)(editor + 0x23e58) = AllocWithFlags(65536, 1);
  ClearAndInitRecord_0202e7c0(*(u8 **)(editor + 0x23e58));
  LoadFile(source, *(u8 **)(editor + 0x23e58));
  LoadAndValidateSaveRecord(*(u8 **)(editor + 0x23e58), 0, 0);
  for (int i = 0; i < 4; ++i)
    ReleaseImageBuffer(editor + 0x1d940 + i * 128);
  Surface image;
  ConstructImageBuffer(&image);
  InitCanvasSurface(&image, 24, 16);
  WritePackedTileRegion(&image, *(u8 **)(editor + 0x23e58) + 256);
  CopyCanvasLayerBuffer(editor + 0x1d940, editor + 0x1ce40 + target_021a2c88 * 256);
  CopySurfacePixelRegion(editor + 0x1d940, 0, 0, target_021a2c84 * 8,
                  target_021a2bc0 * 8, &image, target_021a2bc4 * 8,
                  target_021a2b8c * 8);
  DestructImageBuffer(&image);
}
