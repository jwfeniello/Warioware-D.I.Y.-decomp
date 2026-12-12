/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadRecordFramePart ov017_021f561c_usa_menu_allocation
#define CopyCanvasLayerBuffer target_02012c1c_a2
#define LoadFile target_02001304_a2
#define LoadTwoResources target_0200136c_a1
#define FreeHeapLocked target_0200274c_a1
#define ClearAndInitRecord_0202e7c0 target_0202e7c0_a1
#define GetObjectFrameTiles_02031498 target_02031498_a4
#define gGraphicsPartY target_021a2b8c
#define gGraphicsPartHeight target_021a2bc0
#define gGraphicsPartX target_021a2bc4
#define gGraphicsPartWidth target_021a2c84
#define gGraphicsEditFrame target_021a2c88
#define DestructImageBuffer target_01ff81fc_a1
#define ConstructImageBuffer target_01ff81c4_a1
#define InitCanvasSurface target_01ff82f0_a3
#define ReleaseImageBuffer target_01ff8364_a1
#define CopySurfacePixelRegion target_01ff84c8_a8
#define WritePackedTileRegion target_01ff8bc4_a2
#define AllocWithFlags target_02002730_a2
#define DoNothing_0200283c target_0200283c_a1
#define ValidateLoadedCreation target_0202d79c_a3
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

#define RECORD_BYTES 0x10000

extern void CopyCanvasLayerBuffer(GraphicsCanvas *destination, GraphicsCanvas *source);
extern s32 LoadFile(s32, s32);
extern s32 LoadTwoResources(s32);
extern s32 FreeHeapLocked(s32);
extern s32 ClearAndInitRecord_0202e7c0(s32);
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
extern void DoNothing_0200283c(void *);
extern void ValidateLoadedCreation(u8 *, s32, s32);

extern unsigned char target_020c88a0[];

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

  LoadTwoResources(((u32)target_02205520));
  DoNothing_0200283c(target_020c88a0);
  if (editor->loadedRecord != 0) {
    FreeHeapLocked((int)editor->loadedRecord);
    editor->loadedRecord = 0;
  }
  record = AllocWithFlags(RECORD_BYTES, 1);
  editor->loadedRecord = record;
  ClearAndInitRecord_0202e7c0((int)record);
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
