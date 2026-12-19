/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetViewFade ov002_021e5300_usa_related_routine
#define __dynamic_cast target_020b6384
#define gNoCallback target_020bfc00
#define gTypeInfoCDisplayObject target_020c0544
#define typeinfo_CDisplayObjectFade target_020c0570
/* NAMES END */
typedef int s32;
#include "wwdiy/shop.h"
#define NULL 0

extern SceneCallback gNoCallback;
/* RTTI descriptors for __dynamic_cast: the control base class and the fade's
 * class. */
extern s32 gTypeInfoCDisplayObject;
extern s32 typeinfo_CDisplayObjectFade;
s32 __dynamic_cast(s32 *, s32 *, s32 *, s32);

/* Done callback of the fade-in that ends a view change (step 30): sets the
 * fade back to cover both screens (SceneFade.engines =
 * GRAPHICS_SUB_ENGINE | GRAPHICS_MAIN_ENGINE) and clears its done
 * callback. */
void ResetViewFade(ShopScene *scene, s32 *control) {
    s32 *fade = control;
    if (fade != NULL) {
        fade = (s32 *)__dynamic_cast(fade, &gTypeInfoCDisplayObject, &typeinfo_CDisplayObjectFade, -1);
    }
    if (fade == NULL) {
        return;
    }
    ((SceneFade *)fade)->engines = GRAPHICS_SUB_ENGINE | GRAPHICS_MAIN_ENGINE;
    ((SceneFade *)fade)->done = gNoCallback;
}
