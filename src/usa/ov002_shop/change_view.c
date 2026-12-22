typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
#include "wwdiy/shop.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_display.h"


extern SceneCallback gShopSteps[];
/* CancelShelfLoad: called with the shelf before a view change. */
s32 target_0204020c(Shelf *);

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
