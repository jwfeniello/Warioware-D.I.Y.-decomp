/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsMedalLocked ov010_021dffc8_usa_context
/* NAMES END */
#include "wwdiy/diy_data.h"

extern unsigned char gMedalStates[];

/* Returns 1 when medal `medal` is MEDAL_LOCKED (not earned yet). */
int IsMedalLocked(DiyData *data, int medal) {
    if (gMedalStates[medal] == MEDAL_LOCKED) {
        return 1;
    }
    return 0;
}
