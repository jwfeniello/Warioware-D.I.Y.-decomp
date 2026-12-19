/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectStoreTab ov005_021f3d1c_usa_Function
#define SetControlVisibility target_0200ea20
#define SetFooterButton target_0220185c
#define gCenterStoreColumns target_02203aec
#define SelectStoreTab_data_02204fa4 target_02204fa4
#define SetSelectedStoreCell target_021f5b2c
#define HighlightControl target_02201a5c
#define DrawThemeDates target_021f57c4
#define DrawThemeTitle target_021f5970
#define DrawThemeFlagNumbers target_021f5654
#define SelectStoreCell target_021f43c0
#define gMessageBank target_021a2760
#define gCenterStoreRows target_02203af8
#define gNoCallback target_020bfc00
#define ShowChosenTheme target_021f3868
#define JumpObjectMotionToEnd target_0200e360
#define FinishSpriteImageAnimation target_0200ac00
#define _s32_div_f target_020b3f68
#define SortStoreGames target_021f5310
#define SetSpriteAnimationIndex target_0200aa2c
#define SizeStoreScrollThumb target_021f6de4
#define ShowThemeFlagNumbers target_021f473c
#define SetBoardScreen target_021fa784
#define SetSelectionMarkShape target_022025a8
#define GetStoreCellGame target_021f5b68
#define IsStoreGameOwned target_021f5cd0
#define SelectControl target_02201b00
#define GetMessageString target_0200c3cc
#define ShowHint target_021fc71c
/* NAMES END */
#include "wwdiy/center.h"
#include "wwdiy/center_exchange.h"
extern "C" CenterWork *gCenterWork;
extern "C" u8 gMessageBank[];
extern "C" signed char gCenterStoreColumns[]; /* games in a row of a shelf: {2, 1, 2} */
extern "C" signed char gCenterStoreRows[]; /* rows shown: {3, 3, 2} */
extern "C" int SelectStoreTab_data_02204fa4;           /* 1 */
extern "C" SceneCallback gNoCallback;

extern "C" void SetSelectedStoreCell(CenterScene *, int cell);
extern "C" void SetControlVisibility(void *, int);
extern "C" void HighlightControl(CenterScene *, void *, int pressed, int);
extern "C" void ShowChosenTheme(CenterScene *, void *flag);
extern "C" void JumpObjectMotionToEnd(void *);
extern "C" void FinishSpriteImageAnimation(void *);
extern "C" void DrawThemeDates(CenterScene *);
extern "C" void DrawThemeTitle(CenterScene *);
extern "C" void DrawThemeFlagNumbers(CenterScene *);
extern "C" int _s32_div_f(int, int);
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

#define SPRITE(i) ((u8 *)scene->storeSprites + (i) * sizeof(MenuSprite))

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
        SetControlVisibility(SPRITE(i), 0);
        shown[i] = 0;
    }
    for (i = CENTER_STORE_WEEKLY; i < CENTER_STORE_THEME + 1; i++) {
        SetControlVisibility(SPRITE(i), 1);
        HighlightControl(scene, SPRITE(i), 0, 1);
    }
    HighlightControl(scene, SPRITE(gCenterWork->store.tab + CENTER_STORE_WEEKLY), 1, themeOnly == 0);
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
        shown[CENTER_STORE_SORT_NAME] = 1;
        shown[CENTER_STORE_SORT] = count > 0;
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
        hasThemes = 1;
        shown[CENTER_STORE_DETAILS] = count != 0;
        if (count != 0) {
            int x = (count - 1) * 0x2b + 0x21;
            unsigned int j;
            for (j = 0; j < gCenterWork->store.themeCount; j++) {
                shown[j + CENTER_STORE_THEME_NEXT] = 1;
                if (themeOnly == 0) {
                    ((MenuSprite *)SPRITE(j + CENTER_STORE_THEME_NEXT))->x = x;
                    x -= 0x2b;
                }
            }
            if (themeOnly == 0) {
                u8 *flag = (u8 *)&scene->storeSprites[CENTER_STORE_THEME_NEXT] +
                           gCenterWork->store.theme * sizeof(MenuSprite);
                ShowChosenTheme(scene, flag);
                JumpObjectMotionToEnd(flag);
                FinishSpriteImageAnimation(flag + 0xc8);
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
        /* work->store.themeItemCounts[theme]; the index is added to the
         * offset first */
        work->store.itemCount = *(int *)((u8 *)work + (work->store.theme * 4 +
                                                       OFFSET_OF(CenterWork, store.themeItemCounts)));
        work = gCenterWork;
        maxRows = 0x18;
        /* "Announcing challenge winners! ...", "This is where
         * challenge-winning games will show up...eventually." */
        message = work->store.itemCount ? CENTER_MESSAGE(0x2A) : CENTER_MESSAGE(0x2B);
        break;
    }
    }
    {
        CenterWork *w = gCenterWork;
        int t = w->store.tab;
        int columns = gCenterStoreColumns[t];
        int positions = _s32_div_f(columns + w->store.itemCount - 1, columns) - (gCenterStoreRows[t] - 1);
        work->store.rowCount = (SelectStoreTab_data_02204fa4 < positions) ? positions : SelectStoreTab_data_02204fa4;
        w = gCenterWork;
        w->store.rowCount = (maxRows < w->store.rowCount) ? maxRows : w->store.rowCount;
    }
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
            SetControlVisibility(SPRITE(i), 1);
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
            SelectControl(scene, (u8 *)scene->storeRows +
                                                        gCenterWork->store.cell * sizeof(MenuSprite),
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
