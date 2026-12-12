/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadRecordBackgroundPart ov017_021f54bc_usa_LoadGraphicsSelectionRegion
#define gGraphicsEditFrame target_021a2c88
#define gGraphicsPartHeight target_021a2bc0
#define gGraphicsPartX target_021a2bc4
#define gGraphicsPartY target_021a2b8c
#define gGraphicsPartWidth target_021a2c84
#define LoadTwoResources target_0200136c
#define FreeHeapLocked target_0200274c
#define ClearAndInitRecord_0202e7c0 target_0202e7c0
#define LoadFile target_02001304
#define ValidateLoadedCreation target_0202d79c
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
#include "wwdiy/graphics_editor.h"

#define RECORD_BYTES 0x10000
#define RECORD_BACKGROUND 0x100 /* 192x128 background, 24 x 16 tiles, packed */

extern "C" {
extern int gGraphicsEditFrame; /* frame being edited */
extern int gGraphicsPartHeight, gGraphicsPartX, gGraphicsPartY, gGraphicsPartWidth; /* part height, x, y, width (tiles) */
extern u8 target_02205520[];
void LoadTwoResources(u8 *), FreeHeapLocked(u8 *), ClearAndInitRecord_0202e7c0(u8 *),
    LoadFile(u8 *, u8 *), ValidateLoadedCreation(u8 *, int, int),
    ReleaseImageBuffer(GraphicsCanvas *), ConstructImageBuffer(GraphicsSurface *),
    InitCanvasSurface(GraphicsSurface *, int, int), WritePackedTileRegion(GraphicsSurface *, u8 *),
    CopyCanvasLayerBuffer(GraphicsCanvas *destination, GraphicsCanvas *source),
    CopySurfacePixelRegion(GraphicsCanvas *, int, int, int, int, GraphicsSurface *, int, int),
    DestructImageBuffer(GraphicsSurface *);
u8 *AllocWithFlags(int, int);
}

/* Reads the record file `source` into loadedRecord and puts the part
 * region (part x/y/width/height) of its background into loadedFrames[0],
 * sized like the current frame's canvas. */
extern "C" void LoadRecordBackgroundPart(GraphicsEditor *editor,
                                                               u8 *source) {
  LoadTwoResources(target_02205520);
  if (editor->loadedRecord) {
    FreeHeapLocked(editor->loadedRecord);
    editor->loadedRecord = 0;
  }
  editor->loadedRecord = AllocWithFlags(RECORD_BYTES, 1);
  ClearAndInitRecord_0202e7c0(editor->loadedRecord);
  LoadFile(source, editor->loadedRecord);
  ValidateLoadedCreation(editor->loadedRecord, 0, 0);
  for (int i = 0; i < GRAPHICS_CANVAS_FRAMES; ++i)
    ReleaseImageBuffer(&editor->loadedFrames[i]);
  GraphicsSurface image;
  ConstructImageBuffer(&image);
  InitCanvasSurface(&image, 24, 16);
  WritePackedTileRegion(&image, editor->loadedRecord + RECORD_BACKGROUND);
  CopyCanvasLayerBuffer(&editor->loadedFrames[0], editor->canvas[gGraphicsEditFrame]);
  CopySurfacePixelRegion(&editor->loadedFrames[0], 0, 0, gGraphicsPartWidth * 8,
                  gGraphicsPartHeight * 8, &image, gGraphicsPartX * 8,
                  gGraphicsPartY * 8);
  DestructImageBuffer(&image);
}
