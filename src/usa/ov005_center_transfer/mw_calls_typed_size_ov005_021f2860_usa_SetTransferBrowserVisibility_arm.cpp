/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowStoreShelf ov005_021f2860_usa_SetTransferBrowserVisibility
#define SetFooterButton target_0220185c
#define SetControlVisibility target_0200ea20
#define SetSignalShown target_02201bec
#define HideNote target_02202e40
#define ShowCase target_02201e48
#define SetCenterStep target_021fc004
#define SetTopScreen target_021fa5b0
#define HideFooterButtons target_0220193c
#define HideStoreSprites target_021f46a4
#define gScreens target_020c94f4
/* NAMES END */
#include "wwdiy/center.h"
extern "C" {
extern SceneCallback gCenterSteps[];
extern CenterWork *gCenterWork;
void SetSignalShown(CenterScene *, int, int),
    SetFooterButton(CenterScene *, int button, int enabled, int atOnce),
    HideNote(CenterScene *), ShowCase(CenterScene *, int, int, int),
    SetControlVisibility(void *, int), SetCenterStep(CenterScene *, int, SceneCallback),
    SetTopScreen(CenterScene *, int), HideFooterButtons(CenterScene *),
    HideStoreSprites(CenterScene *),
    target_021f478c(CenterScene *, int, int),      /* DrawStoreRows */
    target_021f3d1c(CenterScene *, int, int, int); /* SelectStoreTab */
}

/* Page function: the store's shelves with their three tabs. Entered from
 * the store's menu it opens the first tab that has games, and the newest
 * theme. */
extern "C" void ShowStoreShelf(CenterScene *scene, int show, int first, int prepare) {
    if (prepare)
        return;
    int entering = 0;
    if (show && first)
        entering = 1;
    int leaving = 0;
    if (!show && !first)
        leaving = 1;
    gCenterWork->store.loading = 0;
    gCenterWork->store.unpacking = 0;
    gCenterWork->store.loadFailed = 0;
    gCenterWork->store.loadDelay = 0;
    if (show) {
        SetSignalShown(scene, 1, 1);
        SceneCallback step = gCenterSteps[CENTER_STEP_UPDATE_STORE_SHELF_2];
        step.adjust -= SCENE_CALLBACK_ADJUST;
        SetCenterStep(scene, 1, step);
        HideFooterButtons(scene);
        scene->footerCallbacks[CENTER_BUTTON_STORE_BACK] = gCenterSteps[CENTER_STEP_PRESS_STORE_SHELF_BACK];
        SetFooterButton(scene, CENTER_BUTTON_STORE_BACK, 1, 0);
        scene->footerCallbacks[CENTER_BUTTON_STORE_RECEIVE] = gCenterSteps[CENTER_STEP_PRESS_STORE_RECEIVE];
        SetFooterButton(scene, CENTER_BUTTON_STORE_RECEIVE, 1, 0);
        scene->footerCallbacks[CENTER_BUTTON_STORE_BIO] = gCenterSteps[CENTER_STEP_START_BIO_DOWNLOAD];
        SetFooterButton(scene, CENTER_BUTTON_STORE_BIO, 1, 0);
        SetFooterButton(scene, CENTER_BUTTON_STORE_BACK, 1, 1);
        SetFooterButton(scene, CENTER_BUTTON_STORE_RECEIVE, 0, 1);
        SetFooterButton(scene, CENTER_BUTTON_STORE_BIO, 0, 1);
        if (first) {
            gCenterWork->store.tab = CENTER_TAB_WEEKLY;
            if (gCenterWork->store.weeklyCount)
                gCenterWork->store.tab = CENTER_TAB_WEEKLY;
            else if (gCenterWork->store.bigNameCount)
                gCenterWork->store.tab = CENTER_TAB_BIG_NAMES;
            else if (gCenterWork->store.themeCount)
                gCenterWork->store.tab = CENTER_TAB_THEMES;
            int themes = gCenterWork->store.themeCount;
            gCenterWork->store.theme = themes > 0 ? themes - 1 : 0;
            SetTopScreen(scene, 1);
        }
    }
    HideStoreSprites(scene);
    if (leaving) {
        ShowCase(scene, 0, 0, 0);
        gScreens[SCREEN_MAIN].bgScroll[2][1] = 0;
        gScreens[SCREEN_MAIN].bgScroll[3][1] = 0;
    }
    if (entering || leaving)
        HideNote(scene);
    SetControlVisibility(&scene->storeList, !leaving);
    SetControlVisibility(&scene->storeDigitList, !leaving);
    SetControlVisibility(&scene->storeRowList, !leaving);
    if (show) {
        scene->focused = 0;
        scene->storeListDirty = 1;
        target_021f478c(scene, 0, 0);
        int tab = gCenterWork->store.tab;
        gCenterWork->store.tab = CENTER_TAB_NONE;
        target_021f3d1c(scene, tab, !first, 0);
    }
}
