/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveShelfAndLeave ov002_021e4448_usa_point_update
#define SaveShelf target_020400f8
#define PlaySoundEffect target_02005ba4
#define StartDisplayFade target_02012198
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern SceneCallback gShopSteps[];
void PlaySoundEffect(void *, s32);
void StartDisplayFade(void *, s32, s32, s32, u8);
void SaveShelf(void *);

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
