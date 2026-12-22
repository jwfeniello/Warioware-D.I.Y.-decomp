typedef int s32;
#include "wwdiy/shop.h"
#include "wwdiy/decls/main_data.h"

s32 ShowButtonStateAndPlaySound();
s32 StartClosingFade();
extern SceneCallback gShopSteps[];

/* Press callback of the stage view's play button (step 31): when gShopSlot
 * is a stage (0-21), presses the button and starts the closing transition
 * into StartStagePlay (SHOP_STEP_PLAY_STAGE), which starts the stage. */
void PlaySelectedStage(ShopScene *scene, s32 button) {
    SceneCallback step;

    if ((gShopSlot >= 0) && (gShopSlot < SHOP_STAGES)) {
        ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
        step = gShopSteps[SHOP_STEP_PLAY_STAGE];
        step.adjust -= SCENE_CALLBACK_ADJUST;
        StartClosingFade(scene, step, 0);
    }
}
