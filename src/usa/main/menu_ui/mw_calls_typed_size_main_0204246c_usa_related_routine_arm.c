/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlaceCaseAuthorLabel main_0204246c_usa_related_routine
#define PlaceCaseAuthorLabel_data_020b8050 target_020b8050
#define PlaceCaseAuthorLabel_data_020b8068 target_020b8068
/* NAMES END */
#include "wwdiy/menu_ui.h"
/* x and y per kind. */
extern const short PlaceCaseAuthorLabel_data_020b8050[];
extern const short PlaceCaseAuthorLabel_data_020b8068[];

/* Moves a sprite (caseAuthor) to its place for the case's kind; nothing
 * for no sprite. */
void PlaceCaseAuthorLabel(CreationCase *box, MenuSprite *sprite) {
    if (!sprite) return;
    int kind = box->kind;
    sprite->x = PlaceCaseAuthorLabel_data_020b8050[kind];
    sprite->y = PlaceCaseAuthorLabel_data_020b8068[kind];
}
