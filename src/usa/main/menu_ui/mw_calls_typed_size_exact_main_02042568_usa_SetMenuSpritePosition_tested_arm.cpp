/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlaceCaseDateSprite main_02042568_usa_SetMenuSpritePosition
#define PlaceCaseDateSprite_data_020b806e target_020b806e
#define PlaceCaseDateSprite_data_020b808c target_020b808c
#define PlaceCaseDateSprite_data_020b80d0 target_020b80d0
/* NAMES END */
#include "wwdiy/menu_ui.h"
/* x and y of the date per kind, and each date sprite's x offset. */
extern "C" const short PlaceCaseDateSprite_data_020b806e[], PlaceCaseDateSprite_data_020b808c[], PlaceCaseDateSprite_data_020b80d0[];

/* Places date sprite `item` (caseDateDigits, DrawCaseDate; stored by
 * SetCaseDateSprite) for the case's kind; nothing for no sprite or
 * an item out of range. */
extern "C" void PlaceCaseDateSprite(CreationCase *box, int item, MenuSprite *sprite) {
  if (!sprite || item < 0 || item >= CASE_DATE_SPRITES)
    return;
  int kind = box->kind;
  sprite->x = PlaceCaseDateSprite_data_020b806e[kind] + PlaceCaseDateSprite_data_020b80d0[item];
  sprite->y = PlaceCaseDateSprite_data_020b808c[kind];
}
