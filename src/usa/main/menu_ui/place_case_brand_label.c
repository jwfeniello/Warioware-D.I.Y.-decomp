#include "wwdiy/menu_ui.h"
/* x and y per kind. */
extern const short PlaceCaseBrandLabel_data_020b80bc[];
extern const short PlaceCaseBrandLabel_data_020b8062[];

/* Moves a sprite (caseBrand) to its place for the case's kind; nothing
 * for no sprite. */
void PlaceCaseBrandLabel(CreationCase *box, MenuSprite *sprite) {
    if (!sprite) return;
    int kind = box->kind;
    sprite->x = PlaceCaseBrandLabel_data_020b80bc[kind];
    sprite->y = PlaceCaseBrandLabel_data_020b8062[kind];
}
