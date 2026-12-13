/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlaceCaseDateSprite main_02042568_usa_SetMenuSpritePosition
/* NAMES END */
#include "wwdiy/menu_ui.h"
/* x and y of the date per kind, and each date sprite's x offset. */
extern "C" const short target_020b806e[], target_020b808c[], target_020b80d0[];

/* Places date sprite `item` (letterSprites, DrawDateTimeSprites; stored by
 * SetMenuSpriteSlotPointer) for the case's kind; nothing for no sprite or
 * an item out of range. */
extern "C" void PlaceCaseDateSprite(CreationCase *box, int item, MenuSprite *sprite) {
  if (!sprite || item < 0 || item >= CASE_DATE_SPRITES)
    return;
  int kind = box->kind;
  sprite->x = target_020b806e[kind] + target_020b80d0[item];
  sprite->y = target_020b808c[kind];
}
