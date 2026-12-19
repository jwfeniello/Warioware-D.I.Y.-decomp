/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RepeatStoreTrackPage ov005_021f77a0_usa_RepeatTransferPageScroll
#define ScrollStoreList target_021f37a0
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
#define gCenterStoreRows target_02203af8
#define IsStoreListScrolling target_021f2d08
/* NAMES END */
#include "wwdiy/center.h"
#define REPEAT_FRAMES 16
extern "C" {
extern CenterWork *gCenterWork;
extern u8 gTouchInput[];
unsigned short *GetTouchPosition(void *);
extern const signed char gCenterStoreRows[]; /* rows of a shelf shown: {3, 3, 2} */
int IsStoreListScrolling(CenterScene *), ScrollStoreList(CenterScene *, void *button, int row);
}

/* Step of the track while it is held: another screenful every 16 frames,
 * until the thumb is under the touch. */
extern "C" void RepeatStoreTrackPage(CenterScene *scene) {
    CenterWork *work = gCenterWork;
    CenterStore *store = &work->store;
    int page = gCenterStoreRows[work->store.tab];
    if (--store->repeatTimer >= 0 || IsStoreListScrolling(scene))
        return;
    int y = GetTouchPosition(gTouchInput)[1];
    int top = scene->storeSprites[CENTER_STORE_THUMB_TOP].y,
        bottom = scene->storeSprites[CENTER_STORE_THUMB_BOTTOM].y;
    if (y < top)
        ScrollStoreList(scene, 0, store->row - page);
    else if (y > bottom)
        ScrollStoreList(scene, 0, store->row + page);
    store->repeatTimer = REPEAT_FRAMES;
}
