/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshMenuPanelAndSetPos ov002_021e2e94_usa_object_setup
#define gNoCallback target_020bfc00
#define RefreshMenuPanelLayout target_021e5ce4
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
extern void RefreshMenuPanelLayout();

/* Done callback of the panel list (gShopSteps[SHOP_STEP_PANEL_AND_SET_POS_B]): lays the item panel
 * out, then makes `control` run RefreshMenuPanelWhenReady (gShopSteps[SHOP_STEP_PANEL_WHEN_READY])
 * every frame. The table entry is read by byte offset, as the matched code
 * was compiled. */
void RefreshMenuPanelAndSetPos(void *scene, ShopControl *control) {
    struct Point step;
    RefreshMenuPanelLayout(scene);
    *(struct Point *)&control->done = gNoCallback;
    step.x = M2C_FIELD(&gShopSteps, s32 *, SHOP_STEP_PANEL_WHEN_READY * 8);
    step.y = M2C_FIELD(&gShopSteps, s32 *, SHOP_STEP_PANEL_WHEN_READY * 8 + 4) - SCENE_CALLBACK_ADJUST;
    *(struct Point *)&control->step = step;
}
