typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/itcm.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_graphics.h"

extern "C" {
/* The game pointer is read as 021a2d24 + 0x28B2C, the same address as
 * GraphicsAppState.game (021cb850). */
void FillCanvas(GraphicsSurface *, int),
    DrawObjectArtIcon(u8 *, GraphicsSurface *, int, int),
    CopyCanvasToVram(GraphicsSurface *, int, int);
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
      DrawObjectArtIcon(game, &canvas, i, FindFirstObjectArt(game, i));
      GraphicsWidget *w = &menu->objectWidgets[i];
      CopyCanvasToVram(&canvas, w->imageEngine | GRAPHICS_OBJ, GetSpriteTileNumber(w->image) << 7);
      u8 selected = i == gGraphicsMenuObject ? 1 : 0;
      w->imagePalette = selected;
    }
  }
  DestructImageBuffer(&canvas);
}
