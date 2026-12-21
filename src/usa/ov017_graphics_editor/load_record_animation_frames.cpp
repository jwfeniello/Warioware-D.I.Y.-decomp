
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

#define RECORD_BYTES 0x10000

extern "C" {
extern u8 target_02205520[];
void SetRomDirectory(u8 *), FreeHeapLocked(u8 *), ClearGame(u8 *),
    LoadFile(u8 *, u8 *), ValidateLoadedCreation(u8 *, int, int),
    WritePackedTileRegion(GraphicsCanvas *, u8 *);
u8 *AllocWithFlags(int, int), *GetObjectFrameTiles_02031498(u8 *, int, int, int);
int GetObjectArtFrameCount(u8 *, int, int);
void ReleaseImageBuffer(GraphicsCanvas *), CopyCanvasLayerBuffer(GraphicsCanvas *destination, GraphicsCanvas *source);
}

/* Reads the record file `source` into loadedRecord and puts every frame of
 * animation `animation` of its object `object` into loadedFrames, each
 * sized like a canvas surface. */
extern "C" void LoadRecordAnimationFrames(GraphicsEditor *editor,
                                                               u8 *source,
                                                               int object,
                                                               int animation) {
  SetRomDirectory(target_02205520);
  if (editor->loadedRecord) {
    FreeHeapLocked(editor->loadedRecord);
    editor->loadedRecord = 0;
  }
  editor->loadedRecord = AllocWithFlags(RECORD_BYTES, 1);
  ClearGame(editor->loadedRecord);
  LoadFile(source, editor->loadedRecord);
  ValidateLoadedCreation(editor->loadedRecord, 0, 0);
  int count = GetObjectArtFrameCount(editor->loadedRecord, object, animation);
  for (int i = 0; i < GRAPHICS_CANVAS_FRAMES; ++i)
    ReleaseImageBuffer(&editor->loadedFrames[i]);
  for (int i = 0; i < count; ++i) {
    /* canvas + i: the surface after canvas[0][0], as the retail code
     * indexes it (canvas[i / 2][i % 2]). */
    GraphicsCanvas *frame = &editor->loadedFrames[i];
    CopyCanvasLayerBuffer(frame, &editor->canvas[0][0] + i);
    WritePackedTileRegion(
        frame, GetObjectFrameTiles_02031498(editor->loadedRecord, object, animation, i));
  }
}
