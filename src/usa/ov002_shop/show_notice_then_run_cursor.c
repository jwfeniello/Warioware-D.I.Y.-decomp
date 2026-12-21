#include "wwdiy/shop.h"

extern SceneCallback gNoCallback;
extern SceneCallback gShopSteps[];
extern void ShowPendingNotice();

/* Shows the pending notification, then makes `control` run
 * SHOP_STEP_UPDATE_CURSOR every frame instead of its done callback. */
void ShowNoticeThenRunCursor(void *scene, ShopControl *control) {
    SceneCallback step;
    ShowPendingNotice(scene);
    control->done = gNoCallback;
    step = gShopSteps[SHOP_STEP_UPDATE_CURSOR];
    step.adjust -= SCENE_CALLBACK_ADJUST;
    control->step = step;
}
