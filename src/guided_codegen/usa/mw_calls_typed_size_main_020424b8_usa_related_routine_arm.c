/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTextControlPos22C main_020424b8_usa_related_routine
/* NAMES END */
#include "wwdiy/menu_ui.h"
/* x and y per kind. */
extern const short target_020b80bc[];
extern const short target_020b8062[];

/* Moves a sprite (sprite22C) to its place for the case's kind; nothing
 * for no sprite. */
void GetTextControlPos22C(CreationCase *box, MenuSprite *sprite) {
    if (!sprite) return;
    int kind = box->kind;
    sprite->x = target_020b80bc[kind];
    sprite->y = target_020b8062[kind];
}
