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
