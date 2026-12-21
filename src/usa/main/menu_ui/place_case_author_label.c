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
