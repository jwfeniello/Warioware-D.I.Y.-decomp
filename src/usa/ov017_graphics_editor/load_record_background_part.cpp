
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

#define RECORD_BYTES 0x10000
#define RECORD_BACKGROUND 0x100 /* 192x128 background, 24 x 16 tiles, packed */

extern "C" {
extern int gGraphicsEditFrame; /* frame being edited */
extern int gGraphicsPartHeight, gGraphicsPartX, gGraphicsPartY, gGraphicsPartWidth; /* part height, x, y, width (tiles) */
extern u8 target_02205520[];
void SetRomDirectory(u8 *), FreeHeapLocked(u8 *), ClearGame(u8 *),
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
  SetRomDirectory(target_02205520);
  if (editor->loadedRecord) {
    FreeHeapLocked(editor->loadedRecord);
    editor->loadedRecord = 0;
  }
  editor->loadedRecord = AllocWithFlags(RECORD_BYTES, 1);
  ClearGame(editor->loadedRecord);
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
