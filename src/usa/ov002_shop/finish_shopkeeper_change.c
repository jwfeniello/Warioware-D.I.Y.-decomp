typedef int s32;
#include "wwdiy/shop.h"

extern SceneCallback gNoCallback;
void SetMotionReverse(void *, s32);
void LoadShopkeeperPicture(void *, s32);
void OpenMessageWindow(void *, s32);

/* Step: redraws the text field sprite (sprites17900[0]) with the tiles
 * of its id, stops its animation and callback, and sets the message
 * window's value to 0x18. */
void FinishShopkeeperChange(ShopScene *scene, ShopControl *control) {
    control->callbackAC = gNoCallback;
    LoadShopkeeperPicture(&scene->sprites17900[0], (s32) scene->sprites17900[0].id);
    SetMotionReverse(&scene->sprites17900[0], 0);
    scene->sprites17900[0].done = gNoCallback;
    OpenMessageWindow(scene->base.messageWindow, 0x18);
}
