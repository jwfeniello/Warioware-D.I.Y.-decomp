/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetStoreScrollDirection ov005_021f5d6c_usa_recovered_types
/* NAMES END */
#include "wwdiy/center.h"
extern CenterWork *gCenterWork;

/* Which way the store's list is scrolling. */
enum { SCROLL_NONE = 0, SCROLL_UP = 1, SCROLL_DOWN = 2 };
/* The direction of the scroll under way, SCROLL_NONE when the list is at
 * rest. */
int GetStoreScrollDirection(void) {
    int toRow;
    CenterStore *store;
    int fromRow;

    store = &gCenterWork->store;
    toRow = store->toRow;
    fromRow = store->fromRow;
    if (fromRow == toRow) {
        return SCROLL_NONE;
    }
    if (fromRow < toRow) {
        return SCROLL_DOWN;
    }
    return SCROLL_UP;
}
