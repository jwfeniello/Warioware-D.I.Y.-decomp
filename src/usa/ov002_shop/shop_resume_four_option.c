typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/shop.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_graphics.h"
#define NULL 0

extern SceneCallback gNoCallback;
void SetUpShopScene(ShopScene *);
void SetViewDisplay(ShopScene *, u32, s32, s32);
void LoadViewBackgrounds(ShopScene *, u32, s32, s32);
void SetUpViewControls(ShopScene *, u32);
void SelectHomeOption(ShopScene *, s32, s32);
void RankShopSales(ShopScene *, void *, s32);

/* Vtable slot 13: starts the shop again in the view kept in gShopView
 * (probably when it comes back from another scene): sets the scene up,
 * ranks the scores, shows the fade and loads the view. */
void ResumeShopScene(ShopScene *scene) {
    scene->view = (u32) gShopView;
    SetUpShopScene(scene);
    RankShopSales(scene, NULL, 0);
    StartDisplayFade(&scene->fade, 1, 0x10, 1, 1U);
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
