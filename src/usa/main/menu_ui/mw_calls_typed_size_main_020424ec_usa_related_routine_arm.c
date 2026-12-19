/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlaceCaseOriginLabel main_020424ec_usa_related_routine
/* NAMES END */
#include "wwdiy/menu_ui.h"
/* x and y per kind. */
extern const short target_020b80b0[];
extern const short target_020b8056[];

/* Moves a sprite (caseOriginLabel) to its place for the case's kind; nothing
 * for no sprite. */
void PlaceCaseOriginLabel(CreationCase *box, MenuSprite *sprite) {
    if (!sprite) return;
    int kind = box->kind;
    sprite->x = target_020b80b0[kind];
    sprite->y = target_020b8056[kind];
}
