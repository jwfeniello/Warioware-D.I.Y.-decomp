/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadRecordFrame ov017_021f5b10_usa_LoadGraphicsSelectionFrame
#define LoadTwoResources target_0200136c
#define FreeHeapLocked target_0200274c
#define ClearAndInitRecord_0202e7c0 target_0202e7c0
#define LoadFile target_02001304
#define ValidateLoadedCreation target_0202d79c
#define WritePackedTileRegion target_01ff8bc4
#define AllocWithFlags target_02002730
#define GetObjectFrameTiles_02031498 target_02031498
#define GetObjectArtFrameCount target_02031458
#define InitCanvasSurface target_01ff82f0
/* NAMES END */

typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

#define RECORD_BYTES 0x10000

extern "C" {
extern u8 target_02205520[];
void LoadTwoResources(u8 *), FreeHeapLocked(u8 *), ClearAndInitRecord_0202e7c0(u8 *),
    LoadFile(u8 *, u8 *), ValidateLoadedCreation(u8 *, int, int),
    WritePackedTileRegion(GraphicsCanvas *, u8 *);
u8 *AllocWithFlags(int, int), *GetObjectFrameTiles_02031498(u8 *, int, int, int);
int GetObjectArtFrameCount(u8 *, int, int);
void InitCanvasSurface(GraphicsCanvas *, int, int);
}

/* Reads the record file `source` into loadedRecord and puts frame `frame`
 * of animation `animation` of its object `object` into loadedFrames[0] as
 * a 16x16 surface at 8 bpp. */
extern "C" void
LoadRecordFrame(GraphicsEditor *editor, u8 *source, int object,
                                              int animation, int frame) {
  LoadTwoResources(target_02205520);
  if (editor->loadedRecord) {
    FreeHeapLocked(editor->loadedRecord);
    editor->loadedRecord = 0;
  }
  editor->loadedRecord = AllocWithFlags(RECORD_BYTES, 1);
  ClearAndInitRecord_0202e7c0(editor->loadedRecord);
  LoadFile(source, editor->loadedRecord);
  ValidateLoadedCreation(editor->loadedRecord, 0, 0);
  GetObjectArtFrameCount(editor->loadedRecord, object, animation);
  editor->loadedFrames[0].surface.format = CANVAS_8BPP;
  InitCanvasSurface(&editor->loadedFrames[0], 2, 2);
  WritePackedTileRegion(&editor->loadedFrames[0], GetObjectFrameTiles_02031498(editor->loadedRecord,
                                                    object, animation, frame));
}
