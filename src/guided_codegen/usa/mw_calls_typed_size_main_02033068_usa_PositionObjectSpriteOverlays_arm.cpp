/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionObjectSpriteOverlays main_02033068_usa_PositionObjectSpriteOverlays
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
#include "wwdiy/microgame_engine.h"

// OAM attr2 as bits: the priority is bits 10-11.
struct OAM {
  unsigned short rest : 10, priority : 2, other : 4;
};
// The parts of a widget used here (the PlayWidget layout of
// wwdiy/microgame_play.h): position 0x14, id 0xbc, image 0xc8, OAM
// attributes 0x164.
#define WIDGET_X 0x14
#define WIDGET_Y 0x16
#define WIDGET_ID 0xbc
#define WIDGET_IMAGE 0xc8
#define WIDGET_ATTRIBUTES 0x164
extern "C" void SetSpriteAnimationIndex(u8 *, short);

// Moves the sprite's two extra widgets with it. The corner widget goes to
// the art's top-right corner and shows animation id + switchOn; it gets
// OAM priority 0 while that corner is inside the play area (32-224 x
// 32-160 on the screen) and 2 outside. The centre widget goes to the
// object's position.
extern "C" void PositionObjectSpriteOverlays(DisplaySprite *sprite) {
  u8 *corner = sprite->cornerWidget;
  if (corner) {
    int half = ((sprite->size + 1) * 16) / 2;
    int top = sprite->y - half;
    int right = sprite->x + half;
    *(short *)(corner + WIDGET_X) = right;
    *(short *)(corner + WIDGET_Y) = top;
    corner = sprite->cornerWidget;
    SetSpriteAnimationIndex(corner + WIDGET_IMAGE, (short)(corner[WIDGET_ID] + sprite->switchOn));
    if (sprite->x + half >= DISPLAY_SCREEN_OFFSET &&
        sprite->x + half <= DISPLAY_SCREEN_OFFSET + MICROGAME_PLAY_WIDTH &&
        sprite->y - half >= DISPLAY_SCREEN_OFFSET &&
        sprite->y - half <= DISPLAY_SCREEN_OFFSET + MICROGAME_PLAY_HEIGHT)
      ((OAM *)(sprite->cornerWidget + WIDGET_ATTRIBUTES))->priority = 0;
    else
      ((OAM *)(sprite->cornerWidget + WIDGET_ATTRIBUTES))->priority = 2;
  }
  u8 *centre = sprite->centreWidget;
  if (centre) {
    int y = sprite->y, x = sprite->x;
    *(short *)(centre + WIDGET_X) = x;
    *(short *)(centre + WIDGET_Y) = y;
  }
}
