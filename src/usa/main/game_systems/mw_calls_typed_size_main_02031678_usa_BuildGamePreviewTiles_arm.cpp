/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BuildGamePreviewTiles main_02031678_usa_BuildGamePreviewTiles
#define OperatorNew target_02002840
#define ConstructMicrogameRuntime_01ff9bc0 target_01ff9bc0
#define ResetMicrogameRuntime target_01ff9ccc
#define DecodeMicrogameRulesAndInitializeObjects target_01ff9e48
#define ConstructImageBuffer target_01ff81c4
#define InitCanvasSurface target_01ff82f0
#define MIi_CpuCopyFast target_020955c4
#define DestructMicrogameRuntime target_01ff9ca0
#define OperatorDelete_02002878 target_02002878
#define DestructImageBuffer target_01ff81fc
/* NAMES END */
#include "wwdiy/microgame_engine.h"
#include "wwdiy/save.h"

// func_0202c934 (runtime, canvas, drawObjects, drawBorder, scale): draws the
// background and the objects of a running microgame into a canvas, shrunk by
// `scale` (proposed DrawMicrogameThumbnail).
#define DrawMicrogameThumbnail target_0202c934
extern "C" {
MicrogameRuntime *OperatorNew(unsigned),
    *ConstructMicrogameRuntime_01ff9bc0(MicrogameRuntime *);
void ResetMicrogameRuntime(MicrogameRuntime *, int seed),
    DecodeMicrogameRulesAndInitializeObjects(MicrogameRuntime *),
    ConstructImageBuffer(CanvasSurface *),
    InitCanvasSurface(CanvasSurface *, int widthTiles, int heightTiles),
    DrawMicrogameThumbnail(MicrogameRuntime *, CanvasSurface *, int, int, int),
    MIi_CpuCopyFast(const void *source, void *destination, unsigned size),
    DestructMicrogameRuntime(MicrogameRuntime *),  // the destructor (renames file)
    OperatorDelete_02002878(MicrogameRuntime *), DestructImageBuffer(CanvasSurface *);
}

// Makes the game's thumbnail (GAME_PREVIEW): runs the game's start state in a
// temporary runtime, seeded from the header, draws it at half size into a
// 12 x 8-tile canvas and copies the pixels into the game.
extern "C" void BuildGamePreviewTiles(u8 *game) {
  MicrogameRuntime *preview = OperatorNew(sizeof(MicrogameRuntime));
  if (preview)
    preview = ConstructMicrogameRuntime_01ff9bc0(preview);
  ResetMicrogameRuntime(preview, ((CreationHeader *)game)->previewSeed);
  preview->game = game;
  DecodeMicrogameRulesAndInitializeObjects(preview);
  CanvasSurface canvas;
  ConstructImageBuffer(&canvas);
  InitCanvasSurface(&canvas, GAME_PREVIEW_WIDTH_TILES, GAME_PREVIEW_HEIGHT_TILES);
  DrawMicrogameThumbnail(preview, &canvas, 1, 0, 2);
  MIi_CpuCopyFast(canvas.pixels, game + GAME_PREVIEW, GAME_PREVIEW_SIZE);
  if (preview) {
    DestructMicrogameRuntime(preview);
    OperatorDelete_02002878(preview);
  }
  DestructImageBuffer(&canvas);
}
