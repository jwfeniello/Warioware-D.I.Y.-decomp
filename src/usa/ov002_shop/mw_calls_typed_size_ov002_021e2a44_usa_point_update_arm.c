/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseUnlockAnnouncement ov002_021e2a44_usa_point_update
#define gNoCallback target_020bfc00
#define StartMaskTransition target_020463c0
/* NAMES END */
#include "wwdiy/shop.h"

extern SceneCallback gNoCallback;
extern SceneCallback gShopSteps[];
void StartMaskTransition();

/* Done callback at the end of an unlock announcement: closes the text
 * widget, which then runs RestoreDisplayAndClearCallback
 * (SHOP_STEP_RESTORE_DISPLAY). */
void CloseUnlockAnnouncement(ShopScene *scene, ShopControl *control) {
    control->done = gNoCallback;
    StartMaskTransition(&scene->textWidget, 2, 16, -1);
    {
        SceneCallback step = gShopSteps[SHOP_STEP_RESTORE_DISPLAY];
        step.adjust -= SCENE_CALLBACK_ADJUST;
        scene->textWidget.done = step;
    }
}
