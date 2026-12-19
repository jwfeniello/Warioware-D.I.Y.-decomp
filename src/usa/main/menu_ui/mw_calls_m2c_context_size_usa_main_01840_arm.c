/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlaceCaseSprite228 main_02042454_usa_context
/* NAMES END */
#include "wwdiy/menu_ui.h"

/* Places a sprite at (52, 12) on the case, for every kind the same:
 * probably sprite228. */
void PlaceCaseSprite228(CreationCase *box, int sprite) {
    if (sprite != 0) {
        ((MenuSprite *)sprite)->x = 52;
        ((MenuSprite *)sprite)->y = 12;
    }
}
