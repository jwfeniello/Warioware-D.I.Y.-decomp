/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlaceCaseTitle main_02042420_usa_related_routine
#define PlaceCaseTitle_data_020b80a4 target_020b80a4
#define PlaceCaseTitle_data_020b80aa target_020b80aa
/* NAMES END */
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
