#include "wwdiy/center.h"
#include "wwdiy/decls/main_system.h"
#include "wwdiy/decls/ov005_center_transfer.h"
extern "C" {
extern CenterWork *gCenterWork;
void HighlightControl(CenterScene *, void *, int, int), SelectStoreCell(CenterScene *, int);
}

/* Starts scrolling the store's list to `row`; `button` is the arrow
 * pressed, or null for a repeat or a press on the track. Returns 0 when the
 * list is there already. */
extern "C" int ScrollStoreList(CenterScene *scene, MenuSprite *button, int row) {
    CenterStore *store = &gCenterWork->store;
    ClampStoreValue(&row, 0, store->rowCount - 1);
    if (button)
        HighlightControl(scene, button, 1, 1);
    if (store->toRow == row)
        return 0;
    if (!button)
        PlaySoundEffect(scene->soundB, 5);
    store->toRow = row;
    store->scrollFrame = 0;
    SelectStoreCell(scene, -1);
    return 1;
}
