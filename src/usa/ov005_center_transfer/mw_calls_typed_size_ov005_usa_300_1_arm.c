/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearGameSortKey ov005_021efe84_usa_typed
/* NAMES END */
#include "wwdiy/center.h"

/* Gives a game without a valid entry the highest sort key, so that it is
 * listed last when the shelf is sorted by name. */
void ClearGameSortKey(CenterScene *scene, unsigned int *key)
{
    unsigned int i;

    for (i = 0; i < 4; ++i)
        key[i] = -1;
}
