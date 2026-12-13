/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChangeView ov002_021e647c_usa_point_update
#define ShowControlWithParams target_02012198
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/shop.h"

/* The fade's screens and the table entry are accessed through volatile
 * pointers, as the matched code was compiled. */
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK gShopSteps;
extern u32 gShopView;
/* func_0204020c: called with the shelf before a view change. */
s32 target_0204020c(Shelf *);
void ShowControlWithParams(SceneFade *, s32, s32, s32, u8);

/* Changes the view: keeps `view` in ShopScene.view, picks the screens the
 * fade covers by the current view (gShopView: from 1, and from 2-3 to a
 * view below 4, the sub screen; from 2-3 to 4 and up and from 4-7, the
 * main screen; from 0 unchanged), calls func_0204020c on the shelf and
 * fades out over `frames` (8 when 0). InitRecordMenuScene
 * (SHOP_STEP_ENTER_VIEW) enters the view when the fade ends. */
void ChangeView(ShopScene *scene, s32 view, u16 frames) {
    u8 last;
    u16 count;

    scene->view = view;
    count = frames;
    switch (gShopView) {
    default:
        break;
    case SHOP_VIEW_HOME_OPEN:
        VOL_FIELD(&scene->fade, s32 *, 0xC8) = GRAPHICS_SUB_ENGINE; /* engines */
        break;
    case SHOP_VIEW_BOOTH:
    case SHOP_VIEW_FOURTH_BOOTH:
        if ((s32) scene->view < SHOP_VIEW_SHELF) {
            VOL_FIELD(&scene->fade, s32 *, 0xC8) = GRAPHICS_SUB_ENGINE;
        } else {
            VOL_FIELD(&scene->fade, s32 *, 0xC8) = GRAPHICS_MAIN_ENGINE;
        }
        break;
    case SHOP_VIEW_SHELF:
    case 5:
    case 6:
    case 7:
        VOL_FIELD(&scene->fade, s32 *, 0xC8) = GRAPHICS_MAIN_ENGINE;
        break;
    }
    target_0204020c(&scene->shelf);
    if (count == 0) {
        count = 8;
    }
    scene->transitionFrames = count;
    last = 1;
    ShowControlWithParams(&scene->fade, SCENE_FADE_OUT, (s32) scene->transitionFrames, 8, last);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&gShopSteps, u32 *, SHOP_STEP_ENTER_VIEW * 8);
        point.y = VOL_FIELD(&gShopSteps, s32 *, SHOP_STEP_ENTER_VIEW * 8 + 4) - SCENE_CALLBACK_ADJUST;
        *(struct Point *)&scene->fade.done = point;
    }
}
