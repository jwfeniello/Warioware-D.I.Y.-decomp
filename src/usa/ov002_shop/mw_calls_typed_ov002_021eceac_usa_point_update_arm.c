/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfirmNameKeyboard ov002_021eceac_usa_point_update
#define StartDisplayFade target_02012198
#define GetKeyboardResult target_0203b55c
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/shop.h"
#include "wwdiy/save.h"
#define NULL 0

extern SceneCallback gShopSteps[];
extern s32 StartDisplayFade();
extern s32 GetKeyboardResult();
/* data_021a2d5f: gSaveManager.record.playerName. */
extern u8 target_021a2d5f;

/* gShopSteps[61]: closes the keyboard once the screen is dark. */
#define SHOP_STEP_CLOSE_NAME_KEYBOARD 61

/* The name keyboard's confirm callback (SHOP_STEP_NAME_CONFIRMED): writes
 * the keyboard's text into editedName, copies it to SaveRecord.playerName
 * and fades the main screen out over 16 frames; gShopSteps[61] then closes
 * the keyboard. */
void ConfirmNameKeyboard(ShopScene *scene) {
    s32 i;
    u8 *name;
    u8 c;

    GetKeyboardResult(&scene->keyboard, scene->editedName, 0);
    name = (u8 *)&target_021a2d5f;
    if (name != NULL) {
        i = 0;
        do {
            c = scene->editedName[i];
            i += 1;
            *name = c;
            name += 1;
        } while (i < SAVE_NAME_BYTES);
    }
    scene->fade.engines = GRAPHICS_MAIN_ENGINE;
    StartDisplayFade(&scene->fade, SCENE_FADE_OUT, 16, 8, 1);
    {
        SceneCallback step = gShopSteps[SHOP_STEP_CLOSE_NAME_KEYBOARD];
        step.adjust -= SCENE_CALLBACK_ADJUST;
        scene->fade.done = step;
    }
}
