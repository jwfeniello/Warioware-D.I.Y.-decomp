/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartStoreThumbDrag ov005_021f72b0_usa_StartTransferScrollDrag
#define PlaySoundEffect target_02005ba4
#define SetEntryAnimation target_02011960
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
#define SelectStoreCell target_021f43c0
/* NAMES END */
#include "wwdiy/center.h"
extern "C" {
extern SceneCallback gCenterSteps[];
extern CenterWork *gCenterWork;
extern u8 gTouchInput[];
void PlaySoundEffect(void *, int), SetEntryAnimation(void *, int, int pressed),
    SelectStoreCell(CenterScene *, int);
unsigned short *GetTouchPosition(void *);
}

/* The thumb of the store's scroll bar was touched: it follows the touch
 * (DragStoreThumb) until it is let go (ReleaseStoreThumb). Deselects the
 * game and starts the dragging sound. */
extern "C" void StartStoreThumbDrag(CenterScene *scene, MenuSprite *piece) {
    CenterStore *store = &gCenterWork->store;
    PlaySoundEffect(scene->soundB, 5);
    {
        SceneCallback onRelease = gCenterSteps[CENTER_STEP_RELEASE_STORE_THUMB];
        onRelease.adjust -= SCENE_CALLBACK_ADJUST;
        piece->release = onRelease;
    }
    {
        SceneCallback step = gCenterSteps[CENTER_STEP_DRAG_STORE_THUMB];
        step.adjust -= SCENE_CALLBACK_ADJUST;
        piece->step = step;
    }
    store->dragX = GetTouchPosition(gTouchInput)[0];
    store->dragY = GetTouchPosition(gTouchInput)[1];
    for (int i = 0; i < 9; i++)
        SetEntryAnimation(&scene->storeSprites[i + CENTER_STORE_THUMB], 0, 1);
    SetEntryAnimation(&scene->storeSprites[CENTER_STORE_THUMB_TOP], 0, 1);
    SetEntryAnimation(&scene->storeSprites[CENTER_STORE_THUMB_BOTTOM], 0, 1);
    store->dragStart = scene->storeSprites[CENTER_STORE_THUMB].y;
    SelectStoreCell(scene, -1);
    PlaySoundEffect(scene->soundB, 44);
    PlaySoundEffect(scene->soundB, 46);
    store->dragStill = 0;
}
