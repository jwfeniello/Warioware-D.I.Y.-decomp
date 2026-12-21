#include "wwdiy/menu_ui.h"
/* x and y of sprites234[0] per kind. */
extern const short PlaceCaseSprite234_data_020b8092[], PlaceCaseSprite234_data_020b8080[];

/* Places sprite `slot` of the case's sprites234 (SetCaseSprite234
 * calls it when it stores one): 4 pixels apart from the kind's start;
 * nothing for no sprite or a slot out of range. */
void PlaceCaseSprite234(CreationCase *box, int slot, MenuSprite *sprite) {
  if (!sprite)
    return;
  if (slot < 0)
    return;
  if (slot >= CASE_SPRITES_234)
    return;
  int kind = box->kind;
  short x = PlaceCaseSprite234_data_020b8092[kind] + 4 * slot;
  short y = PlaceCaseSprite234_data_020b8080[kind];
  sprite->x = x;
  sprite->y = y;
}
