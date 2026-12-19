/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EnterView ov002_021e501c_usa_Function
#define SetControlVisibility target_0200ea20
#define __dynamic_cast target_020b6384
#define LoadViewBackgrounds target_021e69a8
#define FinishListAnimations target_021ea6d4
#define gSaveManager target_021a2d24
#define gSaveWorkBuffer target_021a5d24
#define AbortShelfLoad target_020402b8
#define SetViewDisplay target_021e66e0
#define SlideInBoothOptionDisplay target_021e5b10
#define ShowBoothSigns target_021eb1ec
#define HideShopControls target_021e751c
#define SelectBoothOption target_021e7d4c
#define SelectRankingBoothOption target_021e7f88
#define ClearCreationHeader target_0202d760
#define WriteSaveAndWait target_0202c25c
#define SetUpShelfView target_021e97e8
#define OpenStageMenu target_021e907c
#define OpenSalesRanking target_021e812c
#define SetSceneTransitionMode target_021e8fe4
#define StartDisplayFade target_02012198
#define gTypeInfoCDisplayObject target_020c0544
#define typeinfo_CDisplayObjectFade target_020c0570
#define gSaveManagerHigh target_021cad24
/* NAMES END */
#pragma always_inline on
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
#include "wwdiy/shop.h"
extern "C" {
void *__dynamic_cast(void *, void *, void *, int);
void AbortShelfLoad(void *);
void SetViewDisplay(void *, int, int, int);
void LoadViewBackgrounds(void *, int, int, int);
void SetControlVisibility(void *, int);
void SlideInBoothOptionDisplay(void *);
void ShowBoothSigns(void *, int, int);
void HideShopControls(void *);
void SelectBoothOption(void *, int, int);
void SelectRankingBoothOption(void *, int, int);
void FinishListAnimations(void *, void *);
void ClearCreationHeader(void *);
void WriteSaveAndWait(void *);
void SetUpShelfView(void *, int, int);
void OpenStageMenu(void *, int);
void OpenSalesRanking(void *, int, int, int);
void SetSceneTransitionMode(void *, int);
void StartDisplayFade(void *, int, int, int, int);
/* RTTI descriptors for __dynamic_cast: the control base class and the fade's
 * class. */
extern u8 gTypeInfoCDisplayObject[], typeinfo_CDisplayObjectFade[];
extern int gShopOption;
/* data_021a5d24 = gSaveManager + 0x3000: SaveManager.workBuffers[0]. */
extern u8 gSaveWorkBuffer[];
extern int gShopEntryMode;
extern int gShopView;
extern u8 gSaveManagerHigh[];
extern u8 gSaveManager[];
extern u8 gShopSteps[];
}
/* Work buffer 0; clearing its first 0x100 bytes (the creation header) is
 * written as an inline member that checks `this`, the shape the matched
 * code has. */
struct WorkBuffer { void ClearHeader() { if (this) ClearCreationHeader(this); } };
/* A callback copied as two words. */
struct Pos { int x, y; };

/* Done callback of the fade-out that ShowMenuEntryControl starts (step 24):
 * enters the view kept in ShopScene.view on the screens the fade covered
 * (SceneFade.engines: GRAPHICS_SUB_ENGINE and/or GRAPHICS_MAIN_ENGINE).
 * After the shelf's manager call it sets the display and loads the
 * backgrounds of the view, then per screen:
 * - sub screen: view 1 hides slideSprites[0]; views 2 and 3 set up the
 *   slot display and the entry animation;
 * - main screen: shows the panel controls, then view 1 shows the pair
 *   list; view 2 selects the booth's option, shows the action list and
 *   clears the work buffer's header (and saves in entry mode 0 when the
 *   save is dirty and the view was the shelf); view 3 the same for booth 3
 *   without saving; view 4 loads the other screen's backgrounds as well
 *   and sets up the record actions; view 5 refreshes the entry display,
 *   view 6 the transition mode, view 7 opens the stage tiles.
 * gShopView becomes the view, and the fade fades back in over
 * transitionFrames with ResetWidgetMotion (SHOP_STEP_RESET_FADE) as its
 * done callback. */
extern "C" void EnterView(ShopScene *scene, void *control)
{
    u8 *fade = (u8 *)control;
    if (fade) fade = (u8 *)__dynamic_cast(fade, gTypeInfoCDisplayObject, typeinfo_CDisplayObjectFade, -1);
    AbortShelfLoad(&scene->shelf);
    if (!fade) return;
    u32 engines = ((SceneFade *)fade)->engines;
    int subScreen = (engines & GRAPHICS_SUB_ENGINE) ? 1 : 0;
    int mainScreen = (engines & GRAPHICS_MAIN_ENGINE) ? 1 : 0;
    SetViewDisplay(scene, scene->view, subScreen, mainScreen);
    LoadViewBackgrounds(scene, scene->view, subScreen, mainScreen);
    if (subScreen) {
        switch (scene->view) {
        case SHOP_VIEW_HOME_OPEN:
            SetControlVisibility(&scene->slideSprites[0], 0);
            break;
        case SHOP_VIEW_BOOTH:
        case SHOP_VIEW_FOURTH_BOOTH:
            SlideInBoothOptionDisplay(scene);
            ShowBoothSigns(scene, 1, 0);
            break;
        }
    }
    if (mainScreen) {
        HideShopControls(scene);
        switch (scene->view) {
        case SHOP_VIEW_HOME_OPEN:
            SetControlVisibility(&scene->pairList, 1);
            break;
        case SHOP_VIEW_BOOTH:
            SelectBoothOption(scene, gShopOption, 1);
            SetControlVisibility(&scene->actionList, 1);
            FinishListAnimations(scene, &scene->actionList);
            ((WorkBuffer *)gSaveWorkBuffer)->ClearHeader();
            if (gShopEntryMode == 0 && gShopView == SHOP_VIEW_SHELF &&
                gSaveManagerHigh[0xb08] != 0) /* SaveManager.dirty */
                WriteSaveAndWait(gSaveManager);
            break;
        case SHOP_VIEW_FOURTH_BOOTH:
            SelectRankingBoothOption(scene, gShopOption, 1);
            SetControlVisibility(&scene->actionList, 1);
            FinishListAnimations(scene, &scene->actionList);
            ((WorkBuffer *)gSaveWorkBuffer)->ClearHeader();
            break;
        case SHOP_VIEW_SHELF:
            /* The view is read again through a volatile access, as the
             * matched code was compiled. */
            LoadViewBackgrounds(scene, *(volatile int *)&scene->view, subScreen == 0,
                                      mainScreen == 0);
            SetUpShelfView(scene, 1, 1);
            break;
        case 7:
            OpenStageMenu(scene, 0);
            break;
        case 5:
            OpenSalesRanking(scene, 0, 0, 0);
            break;
        case 6:
            SetSceneTransitionMode(scene, 0);
            break;
        }
    }
    gShopView = scene->view;
    StartDisplayFade(fade, SCENE_FADE_IN, scene->transitionFrames, 1, 1);
    Pos step = *(Pos *)(gShopSteps + SHOP_STEP_RESET_FADE * 8);
    step.y -= SCENE_CALLBACK_ADJUST;
    *(Pos *)&((SceneFade *)fade)->done = step;
}
