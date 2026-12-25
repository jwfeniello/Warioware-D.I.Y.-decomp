#include "wwdiy/center.h"
extern "C" CenterWork *gCenterWork;

static inline int GetStoreItemCount() { return gCenterWork->store.itemCount; }
static inline void SetStoreOrder(CenterStore *store, int place, int game) {
    store->order[place] = game;
}

/* Sorts the shelf's games by their sort keys into CenterStore.order: an
 * insertion sort on a linked list. */
extern "C" void SortStoreGamesByKey(CenterScene *scene, const unsigned keys[][4]) {
    int prev;
    const unsigned *current, *other;
    int less, equal;
    long count;
    long i;
    long next[CENTER_WEEKLY_GAMES];
    int k;
    long j;
    unsigned a, b;
    int head;

    head = 0;
    next[0] = -1;
    count = GetStoreItemCount();
    for (i = 1; i < count; ++i) {
        prev = -1;
        j = head;
        current = keys[i];
        for (;;) {
            if (j < 0) {
                next[prev] = i;
                next[i] = -1;
                break;
            }
            less = 0;
            equal = 1;
            other = keys[j];
            for (k = 0; k < 4; ++k) {
                b = other[k];
                a = current[k];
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
    for (int n = 0; n < gCenterWork->store.itemCount; ++n) {
        SetStoreOrder(&gCenterWork->store, n, head);
        head = next[head];
    }
}
