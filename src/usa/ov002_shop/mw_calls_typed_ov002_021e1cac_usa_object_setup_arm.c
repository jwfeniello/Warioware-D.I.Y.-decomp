/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowNoticeThenRunCursor ov002_021e1cac_usa_object_setup
#define gNoCallback target_020bfc00
#define ShowPendingNotice target_021e77a8
/* NAMES END */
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
