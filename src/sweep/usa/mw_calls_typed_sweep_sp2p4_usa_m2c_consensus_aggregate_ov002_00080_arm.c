/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetMenuSceneState ov002_021e553c_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define gScreens target_020c94f4
/* NAMES END */
#include "wwdiy/shop.h"

extern SceneCallback gNoCallback;

/* Clears gScreens word 0x23C (sub screen + 0x114) and the item panel's
 * callback. */
void ResetMenuSceneState(ShopScene *scene) {
    SHOP_SCREEN_WORD(0x23C) = 0;
    scene->itemPanel.callback = gNoCallback;
}
