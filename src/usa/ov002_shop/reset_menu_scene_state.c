#include "wwdiy/shop.h"

extern SceneCallback gNoCallback;

/* Clears gScreens word 0x23C (sub screen + 0x114) and the item panel's
 * callback. */
void ResetMenuSceneState(ShopScene *scene) {
    SHOP_SCREEN_WORD(0x23C) = 0;
    scene->itemPanel.callback = gNoCallback;
}
