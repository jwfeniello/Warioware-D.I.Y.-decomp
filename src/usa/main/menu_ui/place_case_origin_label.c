#include "wwdiy/menu_ui.h"
/* x and y per kind. */
extern const short PlaceCaseOriginLabel_data_020b80b0[];
extern const short PlaceCaseOriginLabel_data_020b8056[];

/* Moves a sprite (caseOriginLabel) to its place for the case's kind; nothing
 * for no sprite. */
void PlaceCaseOriginLabel(CreationCase *box, MenuSprite *sprite) {
    if (!sprite) return;
    int kind = box->kind;
    sprite->x = PlaceCaseOriginLabel_data_020b80b0[kind];
    sprite->y = PlaceCaseOriginLabel_data_020b8056[kind];
}
