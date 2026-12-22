typedef int s32;
typedef unsigned char u8;
#include "wwdiy/shop.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_menu_ui.h"
#include "wwdiy/decls/main_system.h"

extern SceneCallback gShopSteps[];

/* Places the item and leaves the shop (step 35; FinishPlacingItem
 * calls it directly when no item rests on the hand): plays sound 9, locks
 * the scene control, lets the shelf save (SaveShelf),
 * fades out over 16 frames and then runs EndShopPlaced
 * (SHOP_STEP_COMMIT_SELECTION_SET). */
void SaveShelfAndLeave(ShopScene *scene) {
    u8 last;

    PlaySoundEffect(scene->base.sounds[0], 9);
    scene->base.control.flag21 = 1;
    scene->base.control.flags |= SCENE_CONTROL_LOCKED;
    SaveShelf(&scene->shelf);
    last = 1;
    StartDisplayFade(&scene->fade, SCENE_FADE_OUT, 0x10, 1, last);
    {
        SceneCallback step = gShopSteps[SHOP_STEP_COMMIT_SELECTION_SET];
        step.adjust -= SCENE_CALLBACK_ADJUST;
        scene->fade.done = step;
    }
}
