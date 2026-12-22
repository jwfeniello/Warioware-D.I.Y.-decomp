
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/itcm.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_game_systems.h"

#define RECORD_BYTES 0x10000
#define RECORD_BACKGROUND 0x100 /* 192x128 background, 24 x 16 tiles, packed */

extern "C" {
extern u8 target_02205520[];
void SetRomDirectory(u8 *), FreeHeapLocked(u8 *), LoadFile(u8 *, u8 *),
    WritePackedTileRegion(GraphicsSurface *, u8 *),
    CopyCanvasLayerBuffer(GraphicsCanvas *destination, GraphicsCanvas *source),
    CopySurfacePixelRegion(GraphicsCanvas *, int, int, int, int, GraphicsSurface *, int, int);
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
