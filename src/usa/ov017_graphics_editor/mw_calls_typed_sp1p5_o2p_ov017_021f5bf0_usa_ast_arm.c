/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUseLoadedGraphicsRecord ov017_021f5bf0_usa_ast
#define gSaveManagerHigh target_021cad24
#define UpdateGraphicsMenuObjects target_021f3ae8
#define CopyCanvasLayerBuffer target_02012c1c
#define GetSpriteTileOffsetForEngine target_020168f8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

void CopyCanvasLayerBuffer(GraphicsCanvas *destination, GraphicsCanvas *source);
extern u8 target_021b5d24[]; /* the game normally edited */
extern GraphicsAppState gSaveManagerHigh;
void GetSpriteTileOffsetForEngine(GraphicsTileLayer *);
void UpdateGraphicsMenuObjects(GraphicsEditor *, s32);

/* Sets animationPlaying and animationPlayingCopy to `use`. When set, shows
 * loadedFrames on the sub engine (subCanvas and their layers) and makes
 * loadedRecord the current game (gSaveManagerHigh.game); when clear, makes
 * target_021b5d24 the current game again. Then refreshes the menu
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
      GetSpriteTileOffsetForEngine(&editor->subLayers[i]);
      i += 1;
    }
    while (i < GRAPHICS_CANVAS_FRAMES);
    gSaveManagerHigh.game = editor->loadedRecord;
    UpdateGraphicsMenuObjects(editor, 0);
    return;
  }
  gSaveManagerHigh.game = target_021b5d24;
  UpdateGraphicsMenuObjects(editor, 0);
}
