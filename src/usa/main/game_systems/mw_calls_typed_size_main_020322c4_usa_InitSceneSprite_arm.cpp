/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructDisplaySprite main_020322c4_usa_InitSceneSprite
#define gDisplaySpriteVtable target_020c0e58
#define ConstructDisplayObject target_0200dc94
/* NAMES END */
#include "wwdiy/microgame_engine.h"

// The widget flag byte (DisplaySprite.flags) as bits. Bit 3 is visible
// (SetControlVisibility); bit 4 is set while a particle widget moves and
// cleared when the display freezes (StartMicrogameSceneEffect). The others
// are not known.
struct SpriteFlags {
  u8 reserved : 4, flag4 : 1, flag5 : 1, flag6 : 1, flag7 : 1;
};
extern "C" {
extern u8 gDisplaySpriteVtable[];  // the sprite's vtable
void ConstructDisplayObject(DisplaySprite *);
}

// Constructs a display sprite (one per microgame object, 0x118 bytes): the
// widget base, then no game, hidden, the main-screen OBJ target, priority
// 3, OAM tiles from DISPLAY_FIRST_TILE, palette 0, no art, the art's own
// frame rate, and flag bit 7 set with bits 4 and 5 cleared.
extern "C" DisplaySprite *ConstructDisplaySprite(DisplaySprite *sprite) {
  ConstructDisplayObject(sprite);
  sprite->vtable = gDisplaySpriteVtable;
  sprite->game = 0;
  sprite->shown = 0;
  sprite->target = DISPLAY_TARGET_MAIN;
  sprite->priority = 3;
  sprite->firstTile = DISPLAY_FIRST_TILE;
  sprite->palette = 0;
  sprite->unknownDC = 1;
  sprite->object = 0;
  sprite->art = 0;
  sprite->frame = 0;
  sprite->unknownEC = 0;
  sprite->unknownF0 = 1;
  sprite->rate = ANIMATION_RATE_DEFAULT;
  sprite->elapsed = 0;
  sprite->offsetX = 0;
  sprite->offsetY = 0;
  sprite->switchOn = 0;
  sprite->flipX = 0;
  sprite->flipY = 0;
  sprite->cornerWidget = 0;
  sprite->centreWidget = 0;
  ((SpriteFlags *)&sprite->flags)->flag7 = 1;
  ((SpriteFlags *)&sprite->flags)->flag4 = 0;
  ((SpriteFlags *)&sprite->flags)->flag5 = 0;
  sprite->block = 0;
  sprite->pixels = 0;
  sprite->size = 0;
  return sprite;
}
