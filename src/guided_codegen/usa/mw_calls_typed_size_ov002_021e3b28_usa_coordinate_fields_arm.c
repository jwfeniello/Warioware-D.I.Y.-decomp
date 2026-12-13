/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlaySelectedStage ov002_021e3b28_usa_coordinate_fields
#define ActivateButtonAndPlaySound target_02037bd4
#define StartClosingFade target_021e63c8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/shop.h"
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

/* A callback copied as two words. */
typedef struct { u32 word[2]; } Copy2;
M2C_UNK ActivateButtonAndPlaySound();
M2C_UNK StartClosingFade();
extern M2C_UNK gShopSteps;
extern s32 gShopSlot;

/* Press callback of the stage view's play button (step 31): when gShopSlot
 * is a stage (0-21), presses the button and starts the closing transition
 * into HandleMenuBadgeSelection (SHOP_STEP_PLAY_STAGE), which starts the
 * stage. The table entry is read by byte offset, as the matched code was
 * compiled. */
void PlaySelectedStage(ShopScene *scene, M2C_UNK button) {
    Copy2 step;

    if (((s32) gShopSlot >= 0) && ((s32) gShopSlot < SHOP_STAGES)) {
        ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
        step = M2C_FIELD(&gShopSteps, const Copy2 *, SHOP_STEP_PLAY_STAGE * 8);
        step.word[1] -= SCENE_CALLBACK_ADJUST;
        StartClosingFade(scene, step, 0);
    }
}
