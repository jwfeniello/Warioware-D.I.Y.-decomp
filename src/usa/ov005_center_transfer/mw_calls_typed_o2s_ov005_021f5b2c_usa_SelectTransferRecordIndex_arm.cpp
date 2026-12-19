/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSelectedStoreCell ov005_021f5b2c_usa_SelectTransferRecordIndex
#define GetStoreCellGame target_021f5b68
/* NAMES END */
#include "wwdiy/center.h"
extern "C" {
extern CenterWork *gCenterWork;
int GetStoreCellGame(CenterScene *, int cell);
}

/* Remembers the selected cell of the store's list and its game; -1 none. */
extern "C" void SetSelectedStoreCell(CenterScene *scene, int cell) {
    gCenterWork->store.cell = cell;
    int selected = gCenterWork->store.cell;
    if (selected < 0)
        gCenterWork->store.item = -1;
    else {
        CenterStore *store = &gCenterWork->store;
        store->item = GetStoreCellGame(scene, selected);
    }
}
