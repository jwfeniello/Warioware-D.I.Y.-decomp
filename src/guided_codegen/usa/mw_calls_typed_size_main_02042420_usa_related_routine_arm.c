/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlaceCaseSprite220 main_02042420_usa_related_routine
/* NAMES END */
#include "wwdiy/menu_ui.h"
/* x and y per kind. */
extern const short target_020b80a4[];
extern const short target_020b80aa[];

/* Moves a sprite (sprite220) to its place for the case's kind in the
 * package layout; nothing for no sprite. */
void PlaceCaseSprite220(CreationCase *box, MenuSprite *sprite) {
    if (!sprite) return;
    int kind = box->kind;
    sprite->x = target_020b80a4[kind];
    sprite->y = target_020b80aa[kind];
}
