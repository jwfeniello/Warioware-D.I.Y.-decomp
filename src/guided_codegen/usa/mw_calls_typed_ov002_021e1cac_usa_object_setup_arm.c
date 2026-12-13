/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowMenuNotificationAndSetPos ov002_021e1cac_usa_object_setup
#define gNoCallback target_020bfc00
#define ShowPendingNotice target_021e77a8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/shop.h"
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

/* A callback copied as two words. */
struct Point {s32 x,y;};
extern struct Point gNoCallback;
extern int gShopSteps;
extern void ShowPendingNotice();

/* Shows the pending notification, then makes `control` run
 * SHOP_STEP_UPDATE_CURSOR every frame instead of its done callback. The
 * table entry is read by byte offset (131 * 8), as the matched code was
 * compiled. */
void ShowMenuNotificationAndSetPos(void *scene, ShopControl *control) {
    struct Point step;
    ShowPendingNotice(scene);
    *(struct Point *)&control->done = gNoCallback;
    step.x = M2C_FIELD(&gShopSteps, s32 *, SHOP_STEP_UPDATE_CURSOR * 8);
    step.y = M2C_FIELD(&gShopSteps, s32 *, SHOP_STEP_UPDATE_CURSOR * 8 + 4) - SCENE_CALLBACK_ADJUST;
    *(struct Point *)&control->step = step;
}
