#include "wwdiy/diy_data.h"
#include "wwdiy/decls/main_data.h"


/* Returns 1 when medal `medal` is MEDAL_LOCKED (not earned yet). */
int IsMedalLocked(DiyData *data, int medal) {
    if (gMedalStates[medal] == MEDAL_LOCKED) {
        return 1;
    }
    return 0;
}
