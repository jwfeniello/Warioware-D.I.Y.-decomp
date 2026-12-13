/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResumeShopScene ov002_021dffc8_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ShowFourOptionMenuScreen ov002_021e1d00_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define SetControlVisibility target_0200ea20
#define SetViewDisplay target_021e66e0
#define LoadViewBackgrounds target_021e69a8
#define ShowControlWithParams target_02012198
#define SetUpShopScene target_021e0124
#define SetUpViewControls target_021e7088
#define SelectHomeOption target_021e7ba8
#define SortMenuEntriesByScore target_021eb5e4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/shop.h"
#define NULL 0

extern SceneCallback gNoCallback;
extern u32 gShopView;
void SetControlVisibility(void *, s32);
void ShowControlWithParams(void *, s32, s32, s32, u8);
void SetUpShopScene(ShopScene *);
void SetViewDisplay(ShopScene *, u32, s32, s32);
void LoadViewBackgrounds(ShopScene *, u32, s32, s32);
void SetUpViewControls(ShopScene *, u32);
void SelectHomeOption(ShopScene *, s32, s32);
void SortMenuEntriesByScore(ShopScene *, void *, s32);

/* Vtable slot 13: starts the shop again in the view kept in gShopView
 * (probably when it comes back from another scene): sets the scene up,
 * ranks the scores, shows the fade and loads the view. */
void ResumeShopScene(ShopScene *scene) {
    scene->view = (u32) gShopView;
    SetUpShopScene(scene);
    SortMenuEntriesByScore(scene, NULL, 0);
    ShowControlWithParams(&scene->fade, 1, 0x10, 1, 1U);
    scene->fade.done = gNoCallback;
    SetViewDisplay(scene, gShopView, 1, 1);
    LoadViewBackgrounds(scene, gShopView, 1, 1);
    SetUpViewControls(scene, gShopView);
}

/* Step (SHOP_STEP_FOUR_OPTION_SCREEN) run on `control` when it is done:
 * switches to the open home view with its first option selected and hides
 * list275C and widget3DC4. */
void ShowFourOptionMenuScreen(ShopScene *scene, ShopControl *control) {
    control->done = gNoCallback;
    gShopView = SHOP_VIEW_HOME_OPEN;
    SetViewDisplay(scene, 1U, 1, 1);
    LoadViewBackgrounds(scene, gShopView, 1, 1);
    SelectHomeOption(scene, 0, 1);
    SetControlVisibility(&scene->list275C, 0);
    scene->list275C.step = gNoCallback;
    SetControlVisibility(&scene->widget3DC4, 0);
    scene->widget3DC4.step = gNoCallback;
}
