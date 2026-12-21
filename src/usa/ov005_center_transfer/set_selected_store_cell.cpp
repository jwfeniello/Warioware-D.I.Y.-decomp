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
