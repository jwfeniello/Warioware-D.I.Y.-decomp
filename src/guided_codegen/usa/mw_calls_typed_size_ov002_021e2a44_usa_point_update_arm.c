/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseUnlockAnnouncement ov002_021e2a44_usa_point_update
#define gNoCallback target_020bfc00
#define StartMaskTransition target_020463c0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/shop.h"
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
extern M2C_UNK gShopSteps;
void StartMaskTransition();

/* Done callback at the end of an unlock announcement: closes the text
 * widget, which then runs RestoreDisplayAndClearCallback (gShopSteps[SHOP_STEP_RESTORE_DISPLAY]). */
void CloseUnlockAnnouncement(ShopScene *scene, ShopControl *control) {
    M2C_FIELD(control, Copy2 *, 0xb4) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    StartMaskTransition(&scene->textWidget, 2, 0x10, -1);
    {
        struct Point { s32 x, y; } point;
        point.x = M2C_FIELD(&gShopSteps, s32 *, SHOP_STEP_RESTORE_DISPLAY * 8);
        point.y = M2C_FIELD(&gShopSteps, s32 *, SHOP_STEP_RESTORE_DISPLAY * 8 + 4) - SCENE_CALLBACK_ADJUST;
        *(struct Point *)&scene->textWidget.done = point;
    }
}
