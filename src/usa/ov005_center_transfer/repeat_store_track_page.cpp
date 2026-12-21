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
