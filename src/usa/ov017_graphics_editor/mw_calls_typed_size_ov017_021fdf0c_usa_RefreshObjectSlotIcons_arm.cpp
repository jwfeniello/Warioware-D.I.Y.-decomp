/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshObjectSlotIcons ov017_021fdf0c_usa_RefreshObjectSlotIcons
#define gSaveManager target_021a2d24
#define gGraphicsMenuObject target_021a2c64
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define InitCanvasSurface target_01ff82f0
#define FillCanvas target_01ff8398
#define DrawObjectArtIcon target_0202cce8
#define CopyCanvasToVram target_01ff8724
#define IsObjectSlotUsed target_02030964
#define FindObjectSlotIndex target_02030f50
#define GetSpriteTileNumber target_0200aa84
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern int gGraphicsMenuObject; /* object chosen on the object screen */
/* The game pointer is read as 021a2d24 + 0x28B2C, the same address as
 * GraphicsAppState.game (021cb850). */
extern unsigned char gSaveManager[];
void ConstructImageBuffer(GraphicsSurface *), DestructImageBuffer(GraphicsSurface *),
    InitCanvasSurface(GraphicsSurface *, int, int), FillCanvas(GraphicsSurface *, int),
    DrawObjectArtIcon(u8 *, GraphicsSurface *, int, int), CopyCanvasToVram(GraphicsSurface *, int, int);
int IsObjectSlotUsed(u8 *, int), FindObjectSlotIndex(u8 *, int), GetSpriteTileNumber(void *);
}

#define GAME_POINTER_OFFSET 0x28b2c
#define MICROGAME_OBJECTS 15
#define ICON_TILES 4 /* the icon canvas is 4x4 tiles, 32 px square */

/* Draws the icon of every used object into a 32 px canvas and copies it to
 * the sprite tiles of its button in the animation source selector
 * (objectWidgets[object]); the chosen object's button gets palette 1, the
 * others palette 0. */
extern "C" void RefreshObjectSlotIcons(GraphicsObjectMenu *menu) {
  GraphicsSurface canvas;
  ConstructImageBuffer(&canvas);
  InitCanvasSurface(&canvas, ICON_TILES, ICON_TILES);
  FillCanvas(&canvas, 0);
  for (int i = 0; i < MICROGAME_OBJECTS; i++) {
    if (IsObjectSlotUsed((*(unsigned char **)(gSaveManager + GAME_POINTER_OFFSET)), i)) {
      u8 *game = (*(unsigned char **)(gSaveManager + GAME_POINTER_OFFSET));
      DrawObjectArtIcon(game, &canvas, i, FindObjectSlotIndex(game, i));
      GraphicsWidget *w = &menu->objectWidgets[i];
      CopyCanvasToVram(&canvas, w->imageEngine | GRAPHICS_OBJ, GetSpriteTileNumber(w->image) << 7);
      u8 selected = i == gGraphicsMenuObject ? 1 : 0;
      w->imagePalette = selected;
    }
  }
  DestructImageBuffer(&canvas);
}
