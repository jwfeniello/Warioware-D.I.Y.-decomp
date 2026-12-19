/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressStoreScrollTrack ov005_021f76a4_usa_PageTransferScrollAtTouch
#define ScrollStoreList target_021f37a0
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
#define gCenterStoreRows target_02203af8
/* NAMES END */
#include "wwdiy/center.h"
#define REPEAT_FRAMES 16
extern "C" {
extern CenterWork *gCenterWork;
extern u8 gTouchInput[];
unsigned short *GetTouchPosition(void *);
extern SceneCallback gCenterSteps[];
extern signed char gCenterStoreRows[]; /* rows of a shelf shown: {3, 3, 2} */
int ScrollStoreList(CenterScene *, void *button, int row);
}

/* The track of the scroll bar was touched: scrolls a screenful up when the
 * touch is above the thumb, down when it is below, and again while held. */
extern "C" void PressStoreScrollTrack(CenterScene *scene, MenuSprite *track) {
    CenterWork *work = gCenterWork;
    CenterStore *store = &work->store;
    int y = GetTouchPosition(gTouchInput)[1];
    int top = scene->storeSprites[CENTER_STORE_THUMB_TOP].y,
        bottom = scene->storeSprites[CENTER_STORE_THUMB_BOTTOM].y;
    {
        SceneCallback onRelease = gCenterSteps[CENTER_STEP_RELEASE_STORE_SCROLL_TRACK_2];
        onRelease.adjust -= SCENE_CALLBACK_ADJUST;
        track->release = onRelease;
    }
    {
        SceneCallback onLeave = gCenterSteps[CENTER_STEP_RELEASE_STORE_SCROLL_TRACK];
        onLeave.adjust -= SCENE_CALLBACK_ADJUST;
        track->leave = onLeave;
    }
    {
        SceneCallback step = gCenterSteps[CENTER_STEP_REPEAT_STORE_TRACK_PAGE];
        step.adjust -= SCENE_CALLBACK_ADJUST;
        track->step = step;
    }
    int page = gCenterStoreRows[work->store.tab];
    if (y < top)
        ScrollStoreList(scene, 0, store->row - page);
    else if (y > bottom)
        ScrollStoreList(scene, 0, store->row + page);
    store->repeatTimer = REPEAT_FRAMES;
}
