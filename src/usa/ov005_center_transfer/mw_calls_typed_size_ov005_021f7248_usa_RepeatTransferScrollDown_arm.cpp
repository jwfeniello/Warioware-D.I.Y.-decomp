/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RepeatStoreScrollDown ov005_021f7248_usa_RepeatTransferScrollDown
#define IsStoreListScrolling target_021f2d08
#define ScrollStoreList target_021f37a0
/* NAMES END */
#include "wwdiy/center.h"
#define REPEAT_FRAMES 8
extern "C" {
extern CenterWork *gCenterWork;
int IsStoreListScrolling(CenterScene *), ScrollStoreList(CenterScene *, void *button, int row);
}

/* Step of the down arrow while it is held. */
extern "C" void RepeatStoreScrollDown(CenterScene *scene) {
    CenterStore *store = &gCenterWork->store;
    if (--store->repeatTimer < 0 && !IsStoreListScrolling(scene)) {
        ScrollStoreList(scene, 0, store->row + 1);
        gCenterWork->store.repeatTimer = REPEAT_FRAMES;
    }
}
