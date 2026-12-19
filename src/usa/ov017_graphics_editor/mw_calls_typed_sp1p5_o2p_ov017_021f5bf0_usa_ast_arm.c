/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUseLoadedGraphicsRecord ov017_021f5bf0_usa_ast
#define gSaveManagerHigh target_021cad24
#define gWorkCreation target_021b5d24
#define UpdateGraphicsMenuObjects target_021f3ae8
#define CopyCanvasLayerBuffer target_02012c1c
#define QueueTileLayerUpload target_020168f8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

void CopyCanvasLayerBuffer(GraphicsCanvas *destination, GraphicsCanvas *source);
extern u8 gWorkCreation[]; /* the game normally edited */
extern GraphicsAppState gSaveManagerHigh;
void QueueTileLayerUpload(GraphicsTileLayer *);
void UpdateGraphicsMenuObjects(GraphicsEditor *, s32);

/* Sets animationPlaying and animationPlayingCopy to `use`. When set, shows
 * loadedFrames on the sub engine (subCanvas and their layers) and makes
 * loadedRecord the current game (gSaveManagerHigh.game); when clear, makes
 * gWorkCreation the current game again. Then refreshes the menu
 * objects. */
void SetUseLoadedGraphicsRecord(GraphicsEditor *editor, u8 use)
{
  s32 i;
  editor->animationPlaying = (editor->animationPlayingCopy = use);
  if (editor->animationPlayingCopy != 0)
  {
    i = 0;
    do
    {
      CopyCanvasLayerBuffer(&editor->subCanvas[i], &editor->loadedFrames[i]);
      QueueTileLayerUpload(&editor->subLayers[i]);
      i += 1;
    }
    while (i < GRAPHICS_CANVAS_FRAMES);
    gSaveManagerHigh.game = editor->loadedRecord;
    UpdateGraphicsMenuObjects(editor, 0);
    return;
  }
  gSaveManagerHigh.game = gWorkCreation;
  UpdateGraphicsMenuObjects(editor, 0);
}
