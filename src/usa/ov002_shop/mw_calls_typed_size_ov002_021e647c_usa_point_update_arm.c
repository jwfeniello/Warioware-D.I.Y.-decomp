/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChangeView ov002_021e647c_usa_point_update
#define StartDisplayFade target_02012198
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
#include "wwdiy/shop.h"


extern SceneCallback gShopSteps[];
extern u32 gShopView;
/* CancelShelfLoad: called with the shelf before a view change. */
s32 target_0204020c(Shelf *);
void StartDisplayFade(SceneFade *, s32, s32, s32, u8);

/* Changes the view: keeps `view` in ShopScene.view, picks the screens the
 * fade covers by the current view (gShopView: from 1, and from 2-3 to a
 * view below 4, the sub screen; from 2-3 to 4 and up and from 4-7, the
 * main screen; from 0 unchanged), calls CancelShelfLoad on the shelf and
 * fades out over `frames` (8 when 0). EnterView
 * (SHOP_STEP_ENTER_VIEW) enters the view when the fade ends. */
void ChangeView(ShopScene *scene, s32 view, u16 frames) {
    u16 count;

    scene->view = view;
    count = frames;
    switch (gShopView) {
    default:
        break;
    case SHOP_VIEW_HOME_OPEN:
        scene->fade.engines = GRAPHICS_SUB_ENGINE;
        break;
    case SHOP_VIEW_BOOTH:
    case SHOP_VIEW_FOURTH_BOOTH:
        if (scene->view < SHOP_VIEW_SHELF) {
            scene->fade.engines = GRAPHICS_SUB_ENGINE;
        } else {
            scene->fade.engines = GRAPHICS_MAIN_ENGINE;
        }
        break;
    case SHOP_VIEW_SHELF:
    case SHOP_VIEW_RANKING:
    case SHOP_VIEW_6:
    case SHOP_VIEW_STAGES:
        scene->fade.engines = GRAPHICS_MAIN_ENGINE;
        break;
    }
    target_0204020c(&scene->shelf);
    if (count == 0) {
        count = 8;
    }
    scene->transitionFrames = count;
    StartDisplayFade(&scene->fade, SCENE_FADE_OUT, scene->transitionFrames, 8, 1);
    {
        SceneCallback step = gShopSteps[SHOP_STEP_ENTER_VIEW];
        step.adjust -= SCENE_CALLBACK_ADJUST;
        scene->fade.done = step;
    }
}
