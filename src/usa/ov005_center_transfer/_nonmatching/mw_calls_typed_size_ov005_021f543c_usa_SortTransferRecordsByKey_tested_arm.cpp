/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SortStoreGamesByKey ov005_021f543c_usa_SortTransferRecordsByKey
/* NAMES END */
#include "wwdiy/center.h"
extern "C" CenterWork *gCenterWork;

/* Sorts the shelf's games by their sort keys into CenterStore.order: an
 * insertion sort on a linked list. */
extern "C" void SortStoreGamesByKey(CenterScene *scene, const unsigned keys[][4]) {
    int count = gCenterWork->store.itemCount;
    int next[CENTER_WEEKLY_GAMES], head = 0;
    next[0] = -1;
    for (int i = 1; i < count; ++i) {
        int prev = -1, j = head;
        const unsigned *current = keys[i];
        for (;;) {
            if (j < 0) {
                next[prev] = i;
                next[i] = -1;
                break;
            }
            const unsigned *other = keys[j];
            int less = 0, equal = 1;
            for (int k = 0; k < 4; ++k) {
                unsigned a = current[k], b = other[k];
                if (a != b) {
                    equal = 0;
                    if (a < b)
                        less = 1;
                    break;
                }
            }
            if (less || equal) {
                next[i] = j;
                if (prev < 0)
                    head = i;
                else
                    next[prev] = i;
                break;
            }
            prev = j;
            j = next[j];
        }
    }
    for (int i = 0; i < gCenterWork->store.itemCount; ++i) {
        gCenterWork->store.order[i] = head;
        head = next[head];
    }
}
