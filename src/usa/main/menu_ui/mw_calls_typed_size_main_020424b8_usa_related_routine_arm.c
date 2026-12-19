/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlaceCaseBrandLabel main_020424b8_usa_related_routine
#define PlaceCaseBrandLabel_data_020b80bc target_020b80bc
#define PlaceCaseBrandLabel_data_020b8062 target_020b8062
/* NAMES END */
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
