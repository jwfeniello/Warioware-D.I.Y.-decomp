typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

#define RECORD_BYTES 0x10000

extern void CopyCanvasLayerBuffer(GraphicsCanvas *destination, GraphicsCanvas *source);
extern s32 LoadFile(s32, s32);
extern s32 SetRomDirectory(s32);
extern s32 FreeHeapLocked(s32);
extern s32 ClearGame(s32);
extern s32 GetObjectFrameTiles_02031498(s32, u32, u32, s32);
extern s32 gGraphicsPartY, gGraphicsPartHeight, gGraphicsPartX, gGraphicsPartWidth; /* part y, height, x, width (tiles) */
extern s32 gGraphicsEditFrame; /* frame being edited */
extern u8 target_02205520[];
extern void * DestructImageBuffer(GraphicsSurface *);
extern void ConstructImageBuffer(GraphicsSurface *);
extern void InitCanvasSurface(GraphicsSurface *, s32, u32);
extern void ReleaseImageBuffer(GraphicsCanvas *);
extern void CopySurfacePixelRegion(GraphicsCanvas *, s32, s32, u32, u32, GraphicsSurface *, s32, s32);
extern void WritePackedTileRegion(GraphicsSurface *, u8 *);
extern void *AllocWithFlags(u32, s32);
extern void CheckMainHeap(void *);
extern void ValidateLoadedCreation(u8 *, s32, s32);

extern unsigned char gMainHeap[];

/* Reads the record file `source` into loadedRecord and puts the part
 * region (part x/y/width/height) of frame `frame` of animation `animation`
 * of its object `object` (an object-sized surface) into loadedFrames[0],
 * sized like the current frame's canvas. */
void LoadRecordFramePart(GraphicsEditor *editor, int source, int object, int animation, u32 frame)
{
  u8 *record;
  u8 *tiles;
  int i;
  GraphicsSurface image;

  SetRomDirectory(((u32)target_02205520));
  CheckMainHeap(gMainHeap);
  if (editor->loadedRecord != 0) {
    FreeHeapLocked((int)editor->loadedRecord);
    editor->loadedRecord = 0;
  }
  record = AllocWithFlags(RECORD_BYTES, 1);
  editor->loadedRecord = record;
  ClearGame((int)record);
  LoadFile(source, (int)editor->loadedRecord);
  ValidateLoadedCreation(editor->loadedRecord, 0, 0);
  i = 0;
  do {
    ReleaseImageBuffer(&editor->loadedFrames[i]);
    i = i + 1;
  } while (i < GRAPHICS_CANVAS_FRAMES);
  ConstructImageBuffer(&image);
  i = (editor->objectSize + 1) * 2; /* object size in tiles */
  InitCanvasSurface(&image, i, i);
  tiles = (u8 *)GetObjectFrameTiles_02031498((int)editor->loadedRecord, object, animation, frame);
  WritePackedTileRegion(&image, tiles);
  CopyCanvasLayerBuffer(&editor->loadedFrames[0], editor->canvas[gGraphicsEditFrame]);
  CopySurfacePixelRegion(&editor->loadedFrames[0], 0, 0, gGraphicsPartWidth << 3, gGraphicsPartHeight << 3, &image,
                gGraphicsPartX << 3, gGraphicsPartY << 3);
  DestructImageBuffer(&image);
  return;
}
