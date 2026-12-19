/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TickStatRowsDelay ov002_021e54e0_usa_pair_copies
#define gNoCallback target_020bfc00
#define ShowStatPanel target_021eae70
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern SceneCallback gNoCallback;
void ShowStatPanel(ShopScene *, s32);

/* Step of the stat list (step 135, set by StartStatRowsDelay):
 * counts scoreDelay down; at 0 sets SHOP_FLAG_BADGE_SHOWN, shows the stat
 * rows unless they are shown already (SHOP_FLAG_STATS_SHOWN), and stops. */
void TickStatRowsDelay(ShopScene *scene, ShopControl *control) {
    u32 delay;
    u8 flags;

    delay = scene->scoreDelay;
    if (delay != 0) {
        scene->scoreDelay = delay - 1;
        return;
    }
    flags = scene->flags | SHOP_FLAG_BADGE_SHOWN;
    scene->flags = flags;
    if (((u32) (flags << 0x18) >> 0x1F) == 0) { /* SHOP_FLAG_STATS_SHOWN clear; a mask
                                                    * test compiles differently */
        ShowStatPanel(scene, 1);
    }
    control->step = gNoCallback;
}
