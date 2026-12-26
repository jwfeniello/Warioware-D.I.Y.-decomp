#include "wwdiy/menu_ui.h"
/* x and y of sprites234[0] per kind. */
extern const short PlacePackageNumberCharacter_data_020b8092[], PlacePackageNumberCharacter_data_020b8080[];

/* Places sprite `slot` of the case's sprites234 (SetPackageNumberCharacter
 * calls it when it stores one): 4 pixels apart from the kind's start;
 * nothing for no sprite or a slot out of range. */
void PlacePackageNumberCharacter(CreationCase *box, int slot, MenuSprite *sprite) {
  if (!sprite)
    return;
  if (slot < 0)
    return;
  if (slot >= CASE_SPRITES_234)
    return;
  int kind = box->kind;
  short x = PlacePackageNumberCharacter_data_020b8092[kind] + 4 * slot;
  short y = PlacePackageNumberCharacter_data_020b8080[kind];
  sprite->x = x;
  sprite->y = y;
}
