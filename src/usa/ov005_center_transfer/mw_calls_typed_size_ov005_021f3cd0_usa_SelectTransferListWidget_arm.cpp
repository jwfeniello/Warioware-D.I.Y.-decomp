/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressStoreRow ov005_021f3cd0_usa_SelectTransferListWidget
#define SelectStoreCell target_021f43c0
/* NAMES END */
#include "wwdiy/center.h"
extern "C" {
void SelectStoreCell(CenterScene *, int cell);
}

/* A cell of the store's list was pressed: selects its game. */
extern "C" void PressStoreRow(CenterScene *scene, MenuSprite *pressed) {
    int cell = -1;
    for (int i = 0; i < 8; i++) {
        if (scene->storeRows + i == pressed) {
            cell = i;
            break;
        }
    }
    if (cell < 0)
        return;
    SelectStoreCell(scene, cell);
}
