/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadRecordBackground ov017_021f593c_usa_arena
#define CopyCanvasLayerBuffer target_02012c1c_a2
#define LoadFile target_02001304_a2
#define LoadTwoResources target_0200136c_a1
#define FreeHeapLocked target_0200274c_a1
#define ClearAndInitRecord_0202e7c0 target_0202e7c0_a1
#define AllocWithFlags target_02002730_a2
#define ReleaseImageBuffer target_01ff8364_a1
#define WritePackedTileRegion target_01ff8bc4_a2
#define ValidateLoadedCreation target_0202d79c_a3
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

#define RECORD_BYTES 0x10000
#define RECORD_BACKGROUND 0x100 /* the packed 192x128 background */

extern void CopyCanvasLayerBuffer(GraphicsCanvas *destination, GraphicsCanvas *source);
extern s32 LoadFile(s32, s32);
extern s32 LoadTwoResources(s32);
extern s32 FreeHeapLocked(s32);
extern s32 ClearAndInitRecord_0202e7c0(s32);
extern u8 target_02205520[];
extern void * AllocWithFlags(u32, s32);
extern void ReleaseImageBuffer(GraphicsCanvas *);
extern void WritePackedTileRegion(GraphicsCanvas *, u8 *);
extern void ValidateLoadedCreation(u8 *, s32, s32);

/* Reads the record file `source` into loadedRecord and puts its
 * background into loadedFrames[0], sized like the canvas. */
void LoadRecordBackground(GraphicsEditor *editor, int source)
{
  u8 *record;
  int i;

  LoadTwoResources(((u32)target_02205520));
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
  CopyCanvasLayerBuffer(&editor->loadedFrames[0], &editor->canvas[0][0]);
  WritePackedTileRegion(&editor->loadedFrames[0], editor->loadedRecord + RECORD_BACKGROUND);
  return;
}
