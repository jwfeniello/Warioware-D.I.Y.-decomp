/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetShopkeeper ov002_021ed090_usa_point_update
#define SetMotionReverse target_0200ee2c
#define LoadShopkeeperPicture target_020399c8
#define CloseMessageWindow target_02043ad0
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/shop.h"

extern SceneCallback gShopSteps[];
extern s32 SetMotionReverse();
extern s32 LoadShopkeeperPicture();
extern s32 CloseMessageWindow();

/* Entry 134 of gShopSteps, FinishShopkeeperChange: loads the new picture and
 * opens the message window again. */
#define SHOP_STEP_SHOPKEEPER_CHANGED 134

/* Changes the person at the shop's counter, sprites17900[0], to picture
 * `person` of Conductor.NCGR (0 Abby, 4 Wario). The shop's first tutorial
 * calls it through the script command ScriptCmdShopSpeaker. With `immediate`
 * the picture is only loaded; otherwise the sprite's animation starts, the
 * message window closes, and FinishShopkeeperChange, run from the sprite's
 * callback at 0xAC, loads the picture kept in the sprite's id. */
void SetShopkeeper(ShopScene *scene, s8 person, u8 immediate) {
    if (immediate != 0) {
        LoadShopkeeperPicture(&scene->sprites17900[0], person);
        return;
    }
    scene->sprites17900[0].id = person;
    SetMotionReverse(&scene->sprites17900[0], 1);
    CloseMessageWindow(scene->base.messageWindow, 0);
    {
        SceneCallback step = gShopSteps[SHOP_STEP_SHOPKEEPER_CHANGED];
        step.adjust -= SCENE_CALLBACK_ADJUST;
        ((ShopControl *)&scene->sprites17900[0])->callbackAC = step;
    }
}
