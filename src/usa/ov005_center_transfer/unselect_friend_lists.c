#include "wwdiy/center_exchange.h"

 HighlightControl();

/* Puts the ten page tabs of the friend list back to their plain look. */
void UnselectFriendPages(CenterScene *scene) {
    unsigned int i;

    i = 0;
    do {
        HighlightControl(scene, (i * sizeof(MenuSprite)) + (void *) scene->friendPageTabs, 0, 1);
        i += 1;
    } while (i <= 9U);
}

/* The same for the five rows. */
void UnselectFriendRows(CenterScene *scene) {
    unsigned int i;

    i = 0;
    do {
        HighlightControl(scene, (i * sizeof(MenuSprite)) + (void *) scene->friendRows, 0, 1);
        i += 1;
    } while (i <= 4U);
}
