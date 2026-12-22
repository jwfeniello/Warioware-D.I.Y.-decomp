#include "wwdiy/center.h"
#include "wwdiy/decls/main_lib_nitro.h"
#define SCROLL_FRAMES 5            /* for one row; twice that for a page */
#define ROW_HEIGHT 40
enum { SCROLL_UP = 1, SCROLL_DOWN = 2 }; /* GetStoreScrollDirection */
extern "C" {
extern CenterWork *gCenterWork;
extern SceneCallback gCenterSteps[], gCenterStepLeaveStoreShelfOffline;
int CanRunStep(CenterScene *), IsStoreListScrolling(CenterScene *),
    GetStoreScrollDirection(CenterScene *),
    target_021f478c(CenterScene *, int draw, int),
    ShowWifiErrorWhenClosed(CenterScene *, SceneCallback offline, SceneCallback retry);
void PlaceStoreScrollThumb(CenterScene *), DrawThemeFlagNumbers(CenterScene *),
    target_021f2db0(CenterScene *, int);           /* StepStoreDownload */
}

/* Step of the store's shelves: moves the list while it scrolls, draws the
 * rows again when needed, watches the connection, and in quiet frames goes
 * on with the download of the shelf's list. */
extern "C" void UpdateStoreShelf(CenterScene *scene) {
    /* One variable holds the work block's address and later a result. */
    long value;
    if (!CanRunStep(scene))
        return;
    int scrolling = IsStoreListScrolling(scene);
    if (scrolling) {
        value = (long)gCenterWork;
#define STORE ((CenterWork *)value)->store
        int duration = SCROLL_FRAMES;
        if (abs(STORE.toRow - STORE.fromRow) >= 2)
            duration *= 2;
        scene->storeListDirty = 1;
        ++STORE.scrollFrame;
        STORE.scrollOffset = STORE.scrollFrame * ((STORE.toRow - STORE.fromRow) * ROW_HEIGHT) / duration;
        STORE.row = STORE.fromRow;
        while (GetStoreScrollDirection(scene) == SCROLL_UP && STORE.scrollOffset < 0) {
            STORE.scrollOffset += ROW_HEIGHT;
            --STORE.row;
        }
        while (GetStoreScrollDirection(scene) == SCROLL_DOWN && STORE.scrollOffset >= ROW_HEIGHT) {
            STORE.scrollOffset -= ROW_HEIGHT;
            ++STORE.row;
        }
        if (STORE.scrollFrame == duration) {
            STORE.fromRow = STORE.toRow;
            STORE.scrollOffset = 0;
            STORE.scrollFrame = 0;
            scene->root.flags &= ~SCENE_CONTROL_LOCKED;
        }
#undef STORE
        PlaceStoreScrollThumb(scene);
    }
    if (gCenterWork->store.tab == CENTER_TAB_THEMES)
        DrawThemeFlagNumbers(scene);
    value = (long)target_021f478c(scene, 1, 0);
    if (!ShowWifiErrorWhenClosed(scene, gCenterStepLeaveStoreShelfOffline,
                               gCenterSteps[CENTER_STEP_RESUME_STORE_SHELF]) &&
        !scrolling && !value)
        target_021f2db0(scene, 0);
}
