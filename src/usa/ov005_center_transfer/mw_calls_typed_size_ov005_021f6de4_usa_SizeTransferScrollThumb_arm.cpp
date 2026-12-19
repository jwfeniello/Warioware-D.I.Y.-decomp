/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SizeStoreScrollThumb ov005_021f6de4_usa_SizeTransferScrollThumb
#define gCenterStoreCells target_02203af0
#define gCenterSteps target_02204fa0
#define SizeStoreScrollThumb_data_02204fa8 target_02204fa8
#define PlaceStoreScrollThumb target_021f6f20
/* NAMES END */
#include "wwdiy/center.h"
extern "C" {
extern CenterWork *gCenterWork;
extern signed char gCenterStoreCells[]; /* rows or games on the screen: {6, 3, 4} */
/* The smallest thumb, 8 pixels. The code compares with it through the step
 * table's symbol, which it lies 8 bytes after. */
extern int gCenterSteps[], SizeStoreScrollThumb_data_02204fa8;
void PlaceStoreScrollThumb(CenterScene *);
}

/* Sizes the scroll bar's thumb to the part of the list that is on the
 * screen: whole pieces of 8 pixels from the top and a last one that
 * overlaps them; unused pieces lie on the last. */
extern "C" void SizeStoreScrollThumb(CenterScene *scene) {
    CenterWork *work = gCenterWork;
    CenterStore *store = &work->store;
    int part = store->rowCount <= 1 ? 4096 : (gCenterStoreCells[store->tab] << 12) / store->itemCount;
    int size = part * (work->store.tab == CENTER_TAB_THEMES ? 36 : 71) / 4096;
    int *height = gCenterSteps[2] < size ? &size : &SizeStoreScrollThumb_data_02204fa8;
    store->thumbHeight = *height;
    store->thumbSegments = store->thumbHeight / 8;
    int remain = store->thumbHeight;
    int top = gCenterWork->store.tab == CENTER_TAB_THEMES ? 113 : 78;
    for (int i = 0; i < store->thumbSegments + 1; i++) {
        store->thumbY[i] = remain >= 8 ? top + i * 8 : top + remain + (i - 1) * 8;
        remain -= 8;
    }
    for (int i = store->thumbSegments + 1; i < 9; i++)
        store->thumbY[i] = store->thumbY[store->thumbSegments];
    store->thumbRange = 141 - store->thumbY[8];
    PlaceStoreScrollThumb(scene);
}
