/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartItemPanelWait ov002_021e2e94_usa_object_setup
#define gNoCallback target_020bfc00
#define RefreshMenuPanelLayout target_021e5ce4
/* NAMES END */
#include "wwdiy/shop.h"

extern SceneCallback gNoCallback;
extern SceneCallback gShopSteps[];
extern void RefreshMenuPanelLayout();

/* Done callback of the panel list (SHOP_STEP_PANEL_AND_SET_POS_B): lays the
 * item panel out, then makes `control` run RefreshMenuPanelWhenReady
 * (SHOP_STEP_PANEL_WHEN_READY) every frame. */
void StartItemPanelWait(void *scene, ShopControl *control) {
    SceneCallback step;
    RefreshMenuPanelLayout(scene);
    control->done = gNoCallback;
    step = gShopSteps[SHOP_STEP_PANEL_WHEN_READY];
    step.adjust -= SCENE_CALLBACK_ADJUST;
    control->step = step;
}
