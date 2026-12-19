/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UnselectFriendPages ov005_021fecd8_usa_m2c_sweep_sp2p4_byte_s
#define UnselectFriendRows ov005_021fed1c_usa_m2c_sweep_sp2p4_byte_s
#define HighlightControl target_02201a5c
/* NAMES END */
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
