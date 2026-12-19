/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressStoreSort ov005_021f355c_usa_OpenSelectedTransferItemPrompt
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define HighlightControl target_02201a5c
#define OpenStoreSortWindow target_021f5544
#define SetSelectionMarkShape target_022025a8
#define MoveSelectionMark target_022026f8
#define SetStoreShelfButtons target_021f5a68
/* NAMES END */
#include "wwdiy/center.h"
extern "C" {
extern CenterWork *gCenterWork;
extern SceneCallback gCenterSteps[];
void HighlightControl(CenterScene *, void *, int pressed, int),
    SetSpriteAnimationIndex(void *, short),
    OpenStoreSortWindow(CenterScene *, int message, SceneCallback ok), SetControlVisibility(void *, int),
    SetSelectionMarkShape(CenterScene *, int), MoveSelectionMark(CenterScene *, void *, int),
    SetStoreShelfButtons(CenterScene *, int);
}

/* "Sort Order" on the store's shelves: opens the window "Game Sorting"
 * (0x070085) with "Newest", "Oldest" and "By Title", once the shelf's list
 * is loaded. */
extern "C" void PressStoreSort(CenterScene *scene, MenuSprite *button) {
    CenterStore *store = &gCenterWork->store;
    u8 loaded = 0;
    switch (store->tab) {
    case CENTER_TAB_THEMES:
        loaded = store->themeLoaded[store->theme];
        break;
    case CENTER_TAB_WEEKLY:
        loaded = store->weeklyLoaded;
        break;
    case CENTER_TAB_BIG_NAMES:
        loaded = store->bigNameLoaded;
        break;
    }
    if (loaded) {
        HighlightControl(scene, button, 1, 1);
        store->sortChoice = store->sort;
        /* "By Title", or "Big Name" on that shelf */
        SetSpriteAnimationIndex(scene->sortLabels[CENTER_SORT_NAME].image,
                                gCenterWork->store.tab == CENTER_TAB_WEEKLY ? 86 : 87);
        SceneCallback ok = gCenterSteps[CENTER_STEP_CLOSE_STORE_SORT];
        ok.adjust -= SCENE_CALLBACK_ADJUST;
        OpenStoreSortWindow(scene, CENTER_MESSAGE(0x85), ok);
        SetControlVisibility(&scene->sortRowList, 1);
        SetSelectionMarkShape(scene, 12);
        SetControlVisibility(CENTER_ARRAY(scene, MenuSprite, selectionMarks) + 3, 0);
        MoveSelectionMark(scene, &scene->sortRows[store->sortChoice], 3);
        scene->sortArrowFlip = 0;
        SetSpriteAnimationIndex(scene->sortArrow.image, 93);
        *(int *)((u8 *)&scene->sortArrow + 0xf4) = 0; /* image + 0x2C: stopped */
        SetStoreShelfButtons(scene, 0);
    }
}
