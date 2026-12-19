/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DragStoreThumb ov005_021f73f4_usa_DragTransferScrollThumb
#define gTouchInput target_020c97d8
#define PlaceStoreScrollThumb target_021f6f20
#define GetTouchPosition target_020059b4
#define ClampStoreValue target_021f384c
#define PlaySoundEffect target_02005ba4
#define StopSoundEffect target_02005bb0
/* NAMES END */
#include "wwdiy/center.h"
#define ROW_HEIGHT 40
#define DRAG_SOUND 46
extern "C" {
extern CenterWork *gCenterWork;
extern u8 gTouchInput[];
void PlaceStoreScrollThumb(CenterScene *);
unsigned short *GetTouchPosition(void *);
void ClampStoreValue(int *, int, int), PlaySoundEffect(void *, int),
    StopSoundEffect(void *, int);
}

/* Step of the thumb while it is dragged: scrolls the list with it, and
 * plays the dragging sound only while it moves. */
extern "C" void DragStoreThumb(CenterScene *scene) {
    int oldRow;
    int oldOffset;
    CenterStore *store;
    u8 still;
    store = &gCenterWork->store;
    oldRow = store->row;
    oldOffset = store->scrollOffset;
    int y = store->dragStart + (GetTouchPosition(gTouchInput)[1] - store->dragY);
    int low = store->thumbY[0], high = low + store->thumbRange;
    if (y < low)
        y = low;
    if (y > high)
        y = high;
    int fraction = ((y - low) << 12) / store->thumbRange;
    int pixels = fraction * ((store->rowCount - 1) * ROW_HEIGHT) / 4096;
    store->row = 0;
    while (pixels >= ROW_HEIGHT) {
        pixels -= ROW_HEIGHT;
        store->row++;
    }
    while (pixels < 0) {
        pixels += ROW_HEIGHT;
        store->row--;
    }
    if (store->row >= store->rowCount - 1 || store->row < 0)
        pixels = 0;
    store->scrollOffset = pixels;
    ClampStoreValue(&store->row, 0, store->rowCount - 1);
    still = 0;
    if (oldRow == store->row && oldOffset == store->scrollOffset)
        still = 1;
    if (store->dragStill && !still)
        PlaySoundEffect(scene->soundB, DRAG_SOUND);
    else if (!store->dragStill && still)
        StopSoundEffect(scene->soundB, 1);
    store->dragStill = still;
    scene->storeListDirty = 1;
    PlaceStoreScrollThumb(scene);
}
