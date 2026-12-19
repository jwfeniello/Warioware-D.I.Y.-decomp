/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseStoreThumb ov005_021f7578_usa_ReleaseTransferScrollThumb
#define SetEntryAnimation target_02011960
#define gNoCallback target_020bfc00
#define IsStoreListScrolling target_021f2d08
#define PlaySoundEffect target_02005ba4
#define StopSoundEffect target_02005bb0
/* NAMES END */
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
