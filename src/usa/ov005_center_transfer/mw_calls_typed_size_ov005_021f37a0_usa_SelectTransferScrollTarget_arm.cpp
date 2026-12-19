/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScrollStoreList ov005_021f37a0_usa_SelectTransferScrollTarget
#define ClampStoreValue target_021f384c
#define HighlightControl target_02201a5c
#define PlaySoundEffect target_02005ba4
#define SelectStoreCell target_021f43c0
/* NAMES END */
#include "wwdiy/center.h"
extern "C" {
extern CenterWork *gCenterWork;
void ClampStoreValue(int *, int, int), HighlightControl(CenterScene *, void *, int, int),
    PlaySoundEffect(void *, int), SelectStoreCell(CenterScene *, int);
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
