#include "wwdiy/center.h"
#include "wwdiy/center_exchange.h"
extern "C" CenterWork *gCenterWork;
extern "C" u8 gMessageBank[];
extern "C" signed char gCenterStoreColumns[]; /* games in a row of a shelf: {2, 1, 2} */
extern "C" signed char gCenterStoreRows[]; /* rows shown: {3, 3, 2} */
extern "C" SceneCallback gNoCallback;
/* The compiler's constants start with a 0 and a 1. */
extern "C" const int gCenterConstants[];
#define CENTER_CONSTANT_1 gCenterConstants[1]

extern "C" void SetSelectedStoreCell(CenterScene *, int cell);
extern "C" void SetControlVisibility(void *, int);
extern "C" void HighlightControl(CenterScene *, void *, int pressed, int);
extern "C" void ShowChosenTheme(CenterScene *, void *flag);
extern "C" void JumpObjectMotionToEnd(void *);
extern "C" void FinishSpriteImageAnimation(void *);
extern "C" void DrawThemeDates(CenterScene *);
extern "C" void DrawThemeTitle(CenterScene *);
extern "C" void DrawThemeFlagNumbers(CenterScene *);
extern "C" void SortStoreGames(CenterScene *, int sort);
extern "C" void SetSpriteAnimationIndex(void *, int);
extern "C" void SizeStoreScrollThumb(CenterScene *);
extern "C" void ShowThemeFlagNumbers(CenterScene *, int);
extern "C" void SetBoardScreen(CenterScene *, int);
extern "C" void SetSelectionMarkShape(CenterScene *, int);
extern "C" void SelectStoreCell(CenterScene *, int cell);
extern "C" int GetStoreCellGame(CenterScene *, int cell);
extern "C" int IsStoreGameOwned(CenterScene *, int item);
extern "C" void SetFooterButton(CenterScene *, int button, int enabled, int atOnce);
extern "C" void SelectControl(CenterScene *, void *, SceneCallback);
extern "C" void *GetMessageString(void *, unsigned id);
extern "C" void ShowHint(CenterScene *, void *text, int);

#pragma always_inline on
/* std::max and std::min */
template <class T> static inline const T &Max(const T &a, const T &b) { return a < b ? b : a; }
template <class T> static inline const T &Min(const T &a, const T &b) { return b < a ? b : a; }
static inline void PressTabButton(CenterScene *scene, int button, int atOnce) {
    HighlightControl(scene, &scene->storeSprites[button], 1, atOnce);
}

/* Pixels between the theme shelf's flags, and the first one's place. */
#define FLAG_STEP 0x2b
#define FLAG_X 0x21

/* Opens a tab of the store's shelves: shows the controls it has (the theme
 * shelf adds the flags, dates and "Details"), counts its rows, sets the
 * scroll bar, the sort order's label, the help text and the layout.
 * keepPlace keeps the list's place and the selected game (coming back to the
 * page); themeOnly is a change of theme on the same tab, without the flags'
 * motion. */
extern "C" void SelectStoreTab(CenterScene *scene, int tab, int keepPlace, int themeOnly)
{
    u8 shown[CENTER_STORE_SPRITES];
    int maxRows;
    unsigned int message;
    int hasThemes;
    int i;
    CenterWork *work;

    work = gCenterWork;
    if (tab == work->store.tab)
        return;
    work->store.tab = tab;
    if (keepPlace == 0) {
        gCenterWork->store.row = 0;
        gCenterWork->store.fromRow = 0;
        gCenterWork->store.toRow = 0;
        gCenterWork->store.rowCount = 0;
        gCenterWork->store.scrollOffset = 0;
        SetSelectedStoreCell(scene, -1);
    }
    maxRows = 1;
    hasThemes = 0;
    message = 0;
    for (i = 0; i < CENTER_STORE_SPRITES; i++) {
        SetControlVisibility(&scene->storeSprites[i], 0);
        shown[i] = 0;
    }
    for (i = CENTER_STORE_WEEKLY; i < CENTER_STORE_THEME + 1; i++) {
        SetControlVisibility(&scene->storeSprites[i], 1);
        HighlightControl(scene, &scene->storeSprites[i], 0, 1);
    }
    PressTabButton(scene, gCenterWork->store.tab + CENTER_STORE_WEEKLY, themeOnly ? 0 : 1);
    work = gCenterWork;
    switch (work->store.tab) {
    case CENTER_TAB_WEEKLY: {
        int count = work->store.weeklyCount;
        shown[CENTER_STORE_SORT] = count > 0;
        shown[CENTER_STORE_SORT_NAME] = 1;
        work->store.itemCount = count;
        work = gCenterWork;
        maxRows = 0x32;
        /* "Weekly Games additions have ended ...", "There'll be two new
         * games here just about every week! ..." */
        message = work->store.weeklyEnded ? CENTER_MESSAGE(0x2E) : CENTER_MESSAGE(0x2D);
        break;
    }
    case CENTER_TAB_BIG_NAMES: {
        int count = work->store.bigNameCount;
        shown[CENTER_STORE_SORT] = count > 0;
        shown[CENTER_STORE_SORT_NAME] = 1;
        work->store.itemCount = count;
        work = gCenterWork;
        maxRows = 0x1e;
        /* "Games made by BIG, famous names! ...", "This is where games made
         * by Big Names will eventually show up." */
        message = work->store.itemCount ? CENTER_MESSAGE(0x22) : CENTER_MESSAGE(0x24);
        break;
    }
    case CENTER_TAB_THEMES: {
        unsigned int count = work->store.themeCount;
        shown[CENTER_STORE_DETAILS] = count != 0;
        hasThemes = 1;
        if (count != 0) {
            int x = (count - 1) * FLAG_STEP + FLAG_X;
            unsigned int j;
            for (j = 0; j < gCenterWork->store.themeCount; j++) {
                shown[j + CENTER_STORE_THEME_NEXT] = 1;
                if (themeOnly == 0) {
                    scene->storeSprites[(int)(j + CENTER_STORE_THEME_NEXT)].x = x;
                    x -= FLAG_STEP;
                }
            }
            if (themeOnly == 0) {
                MenuSprite *flags = &scene->storeSprites[CENTER_STORE_THEME_NEXT];
                MenuSprite *flag = &flags[gCenterWork->store.theme];
                ShowChosenTheme(scene, flag);
                JumpObjectMotionToEnd(flag);
                FinishSpriteImageAnimation(flag->image);
            } else {
                DrawThemeDates(scene);
                DrawThemeTitle(scene);
            }
        } else {
            if (themeOnly == 0)
                DrawThemeFlagNumbers(scene);
            DrawThemeDates(scene);
            DrawThemeTitle(scene);
        }
        work = gCenterWork;
        work->store.itemCount = work->store.themeItemCounts[work->store.theme];
        work = gCenterWork;
        maxRows = 0x18;
        /* "Announcing challenge winners! ...", "This is where
         * challenge-winning games will show up...eventually." */
        message = work->store.itemCount ? CENTER_MESSAGE(0x2A) : CENTER_MESSAGE(0x2B);
        break;
    }
    }
    /* The places the list can be scrolled to, at least one. */
    {
        CenterWork *w = gCenterWork;
        int tab = w->store.tab;
        int columns = gCenterStoreColumns[tab];
        work->store.rowCount = Max(CENTER_CONSTANT_1, (columns + w->store.itemCount - 1) / columns -
                                                          (gCenterStoreRows[tab] - 1));
    }
    gCenterWork->store.rowCount = Min(gCenterWork->store.rowCount, maxRows);
    if (keepPlace == 0) {
        SortStoreGames(scene, gCenterWork->store.sort);
    } else {
        CenterWork *w = gCenterWork;
        int sort = w->store.sort;
        int animation = (short)(sort + 0x54);
        if (w->store.tab == CENTER_TAB_BIG_NAMES && sort == CENTER_SORT_NAME)
            animation = 0x57;
        SetSpriteAnimationIndex(scene->storeSprites[CENTER_STORE_SORT_NAME].image, animation);
    }
    for (i = CENTER_STORE_SCROLL_TRACK; i <= CENTER_STORE_THUMB_BOTTOM; i++)
        shown[i] = 1;
    scene->storeSprites[CENTER_STORE_SCROLL_UP].y = (gCenterWork->store.tab == CENTER_TAB_THEMES) ? 0x62 : 0x3f;
    {
        int bottom = scene->storeSprites[CENTER_STORE_SCROLL_DOWN].y;
        int top = scene->storeSprites[CENTER_STORE_SCROLL_UP].y;
        scene->storeSprites[CENTER_STORE_SCROLL_TRACK].y = (top + bottom) / 2;
        scene->storeSprites[CENTER_STORE_SCROLL_TRACK].touchHeight = (bottom - top) / 2;
    }
    SizeStoreScrollThumb(scene);
    for (i = 0; i < CENTER_STORE_SPRITES; i++) {
        if (shown[i] != 0)
            SetControlVisibility(&scene->storeSprites[i], 1);
    }
    SetControlVisibility(&scene->storeCountList, gCenterWork->store.tab == CENTER_TAB_THEMES);
    ShowThemeFlagNumbers(scene, hasThemes);
    if (hasThemes != 0)
        DrawThemeFlagNumbers(scene);
    SetBoardScreen(scene, gCenterWork->store.tab + CENTER_LAYOUT_STORE_H0);
    SetControlVisibility(&scene->boardList, 0);
    SetControlVisibility(&scene->paperList, 0);
    SetControlVisibility(&scene->crateList, 0);
    scene->storeListDirty = 1;
    SetSelectionMarkShape(scene, gCenterStoreColumns[gCenterWork->store.tab] == 1 ? 10 : 9);
    if (keepPlace == 0) {
        SelectStoreCell(scene, -1);
    } else {
        if (gCenterWork->store.cell >= 0) {
            int item = GetStoreCellGame(scene, gCenterWork->store.cell);
            SetFooterButton(scene, CENTER_BUTTON_STORE_RECEIVE,
                            IsStoreGameOwned(scene, item) == 0, 1);
            SetFooterButton(scene, CENTER_BUTTON_STORE_BIO,
                            gCenterWork->store.tab == CENTER_TAB_BIG_NAMES, 1);
            SelectControl(scene, &scene->storeRows[gCenterWork->store.cell],
                          gNoCallback);
        } else {
            SetFooterButton(scene, CENTER_BUTTON_STORE_RECEIVE, 0, 1);
        }
        /* The case on the top screen is still moving: select again. */
        if (((MenuSprite *)&scene->packageCase)->motionX != 0) {
            int cell = gCenterWork->store.cell;
            SetSelectedStoreCell(scene, -1);
            SelectStoreCell(scene, cell);
        }
    }
    ShowHint(scene, GetMessageString(gMessageBank, message), 0);
}
