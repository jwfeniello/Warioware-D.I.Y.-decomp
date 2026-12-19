/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RepeatStoreScrollUp ov005_021f70c4_usa_RepeatTransferScrollUp
#define IsStoreListScrolling target_021f2d08
#define ScrollStoreList target_021f37a0
/* NAMES END */
#include "wwdiy/center.h"
#define REPEAT_FRAMES 8
extern "C" {
extern CenterWork *gCenterWork;
int IsStoreListScrolling(CenterScene *), ScrollStoreList(CenterScene *, void *button, int row);
}

/* Step of the up arrow while it is held: another row every 8 frames, once
 * the list rests. */
extern "C" void RepeatStoreScrollUp(CenterScene *scene) {
    CenterStore *store = &gCenterWork->store;
    if (--store->repeatTimer < 0 && !IsStoreListScrolling(scene)) {
        ScrollStoreList(scene, 0, store->row - 1);
        gCenterWork->store.repeatTimer = REPEAT_FRAMES;
    }
}
