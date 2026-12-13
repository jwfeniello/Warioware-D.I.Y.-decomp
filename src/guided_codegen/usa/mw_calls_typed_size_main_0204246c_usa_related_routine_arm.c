/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlaceCaseTitleLabel main_0204246c_usa_related_routine
/* NAMES END */
#include "wwdiy/menu_ui.h"
/* x and y per kind. */
extern const short target_020b8050[];
extern const short target_020b8068[];

/* Moves a sprite (titleLabel) to its place for the case's kind; nothing
 * for no sprite. */
void PlaceCaseTitleLabel(CreationCase *box, MenuSprite *sprite) {
    if (!sprite) return;
    int kind = box->kind;
    sprite->x = target_020b8050[kind];
    sprite->y = target_020b8068[kind];
}
