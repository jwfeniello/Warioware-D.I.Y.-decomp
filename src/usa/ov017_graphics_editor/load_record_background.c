typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

#define RECORD_BYTES 0x10000
#define RECORD_BACKGROUND 0x100 /* the packed 192x128 background */

extern void CopyCanvasLayerBuffer(GraphicsCanvas *destination, GraphicsCanvas *source);
extern s32 LoadFile(s32, s32);
extern s32 SetRomDirectory(s32);
extern s32 FreeHeapLocked(s32);
extern s32 ClearGame(s32);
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

  SetRomDirectory(((u32)target_02205520));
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
  CopyCanvasLayerBuffer(&editor->loadedFrames[0], &editor->canvas[0][0]);
  WritePackedTileRegion(&editor->loadedFrames[0], editor->loadedRecord + RECORD_BACKGROUND);
  return;
}
