#include "wwdiy/center.h"
#define ROW_HEIGHT 40
#define SCROLL_FRAMES 5            /* UpdateStoreShelf's, for one row */
extern "C" {
extern SceneCallback gNoCallback;
extern CenterWork *gCenterWork;
int IsStoreListScrolling(CenterScene *);
void SetEntryAnimation(void *, int, int pressed), PlaySoundEffect(void *, int), StopSoundEffect(void *, int);
}

/* The thumb was let go: a half shown row scrolls on to the next one. */
extern "C" void ReleaseStoreThumb(CenterScene *scene, MenuSprite *piece) {
    CenterStore *store = &gCenterWork->store;
    store->dragX = 0;
    store->fromRow = store->row;
    store->toRow = store->row;
    if (store->scrollOffset) {
        store->fromRow++;
        store->scrollFrame = ((ROW_HEIGHT - store->scrollOffset) * SCROLL_FRAMES) / ROW_HEIGHT;
    }
    if (IsStoreListScrolling(scene))
        scene->root.flags |= SCENE_CONTROL_LOCKED;
    piece->release = gNoCallback;
    piece->step = gNoCallback;
    for (int i = 0; i < 9; i++)
        SetEntryAnimation(&scene->storeSprites[i + CENTER_STORE_THUMB], 0, 0);
    SetEntryAnimation(&scene->storeSprites[CENTER_STORE_THUMB_TOP], 0, 0);
    SetEntryAnimation(&scene->storeSprites[CENTER_STORE_THUMB_BOTTOM], 0, 0);
    StopSoundEffect(scene->soundB, 8);
    PlaySoundEffect(scene->soundB, 45);
}
