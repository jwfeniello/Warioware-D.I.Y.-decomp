#include "wwdiy/menu_ui.h"

/* Places the title sprite (caseTitle) on the back of the case, at (52, 12)
 * for every kind. */
void PlaceCaseBackTitle(CreationCase *box, int sprite) {
    if (sprite != 0) {
        ((MenuSprite *)sprite)->x = 52;
        ((MenuSprite *)sprite)->y = 12;
    }
}
