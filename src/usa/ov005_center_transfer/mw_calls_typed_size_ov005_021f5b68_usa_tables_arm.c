/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetStoreCellGame ov005_021f5b68_usa_tables
#define gCenterStoreColumns target_02203aec
/* NAMES END */
#include "wwdiy/center.h"
extern signed char gCenterStoreColumns; /* columns of a store shelf, by CenterStoreTab */
extern CenterWork *gCenterWork;

/* The game shown in a cell of the store's list: its index in the downloaded
 * list, through the sorting order. 0 for a cell outside the list. */
int GetStoreCellGame(CenterScene *scene, int cell) {
    int place;

    place = cell + (gCenterWork->store.row * (&gCenterStoreColumns)[gCenterWork->store.tab]);
    if ((place < 0) || (place >= gCenterWork->store.itemCount)) {
        return 0;
    }
    return gCenterWork->store.order[place];
}
