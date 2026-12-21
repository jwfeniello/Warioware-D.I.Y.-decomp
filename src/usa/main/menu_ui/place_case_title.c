#include "wwdiy/menu_ui.h"
/* x and y per kind. */
extern const short PlaceCaseTitle_data_020b80a4[];
extern const short PlaceCaseTitle_data_020b80aa[];

/* Moves a sprite (caseTitle) to its place for the case's kind in the
 * package layout; nothing for no sprite. */
void PlaceCaseTitle(CreationCase *box, MenuSprite *sprite) {
    if (!sprite) return;
    int kind = box->kind;
    sprite->x = PlaceCaseTitle_data_020b80a4[kind];
    sprite->y = PlaceCaseTitle_data_020b80aa[kind];
}
