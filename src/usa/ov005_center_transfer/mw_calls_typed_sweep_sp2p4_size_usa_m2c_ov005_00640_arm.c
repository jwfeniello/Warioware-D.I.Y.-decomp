/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UnselectPartners ov005_021fdb18_usa_m2c_sweep_sp2p4_byte_s
#define HighlightControl target_02201a5c
/* NAMES END */
#include "wwdiy/center_exchange.h"

 HighlightControl();

/* Puts all four rows of the partner search back to their plain look. */
void UnselectPartners(CenterScene *scene) {
    unsigned int i;

    i = 0;
    do {
        HighlightControl(scene, (i * sizeof(MenuSprite)) + (void *) scene->friendChoices, 0, 1);
        i += 1;
    } while (i <= 3U);
}
