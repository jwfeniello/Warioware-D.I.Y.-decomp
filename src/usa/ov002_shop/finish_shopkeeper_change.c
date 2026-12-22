typedef int s32;
#include "wwdiy/shop.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_menu_ui.h"

extern SceneCallback gNoCallback;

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
