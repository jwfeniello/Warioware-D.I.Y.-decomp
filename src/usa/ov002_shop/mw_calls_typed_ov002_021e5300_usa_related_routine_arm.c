/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetViewFade ov002_021e5300_usa_related_routine
#define DynamicCast target_020b6384
#define gNoCallback target_020bfc00
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/shop.h"
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

/* A callback copied as two words. */
typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
/* RTTI descriptors for DynamicCast: the control base class and the fade's
 * class. */
extern s32 target_020c0544;
extern s32 target_020c0570;
s32 DynamicCast(s32 *, M2C_UNK *, M2C_UNK *, s32);

/* Done callback of the fade-in that ends a view change (step 30): sets the
 * fade back to cover both screens (SceneFade.engines =
 * GRAPHICS_SUB_ENGINE | GRAPHICS_MAIN_ENGINE) and clears its done
 * callback. */
void ResetViewFade(ShopScene *scene, s32 *control) {
    s32 *fade = control;
    if (fade != NULL) {
        fade = (s32 *)DynamicCast(fade, &target_020c0544, &target_020c0570, -1);
    }
    if (fade == NULL) {
        return;
    }
    ((SceneFade *)fade)->engines = GRAPHICS_SUB_ENGINE | GRAPHICS_MAIN_ENGINE;
    *(Copy2 *)&((SceneFade *)fade)->done = M2C_FIELD(&gNoCallback, const Copy2 *, 0);
}
