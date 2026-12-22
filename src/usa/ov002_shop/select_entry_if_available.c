typedef int s32;
typedef unsigned char u8;
#include "wwdiy/shop.h"
#include "wwdiy/decls/main_data.h"

void PlayShopButtonSound(ShopScene *, MenuSprite *, s32);
void SelectStage(ShopScene *, s32);

/* Callback of a stage tile: selects the stage when it is not the selected
 * one and is available, and plays the sound. */
void SelectEntryIfAvailable(ShopScene *scene, MenuSprite *tile) {
    u8 stage;

    stage = tile->id;
    if ((gShopSlot != stage) && (scene->stageAvailable[stage] != 0)) {
        SelectStage(scene, (s32) stage);
        PlayShopButtonSound(scene, tile, 0);
    }
}
