/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitMenuButtonFromLayout ov002_021e9a6c_usa_semantic_lines
#define SetEntryAnimation target_02011960_a3
/* NAMES END */
typedef unsigned int u32;
typedef short s16;
typedef unsigned char u8;
typedef unsigned short u16;
#include "wwdiy/shop.h"

extern void SetEntryAnimation(MenuSprite *, int, int);

/* Points `sprite` at layout record `layout` (MenuLayout, wwdiy/menu_ui.h)
 * and takes its frame 0, its position (x at 2, y at 4) and its touch area
 * (bytes 6 and 7, here read as a width and a height in pixels). The scene
 * is not used. The record is read as bytes at those offsets, as the
 * matched code was written. */
void InitMenuButtonFromLayout(void *scene, MenuSprite *sprite, u32 layout)
{
  u8 height;
  u16 y;

  sprite->layout = (const MenuLayout *)layout;
  SetEntryAnimation(sprite, 0, 0);
  y = *(s16 *)(layout + 4);
  sprite->x = *(s16 *)(layout + 2);
  sprite->y = y;
  height = *(u8 *)(layout + 7);
  sprite->touchWidth = (u16)*(u8 *)(layout + 6);
  sprite->touchHeight = (u16)height;
  return;
}
