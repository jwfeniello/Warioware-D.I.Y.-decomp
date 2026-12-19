/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishShipFadeIn ov016_021e27dc_usa_related_routine
#define gNoCallback target_020bfc00
#define gTypeInfoCDisplayObject target_020c0544
#define typeinfo_CDisplayObjectFade target_020c0570
#define __dynamic_cast target_020b6384
/* NAMES END */
#include "wwdiy/ship_screen.h"
#define NULL 0

extern SceneCallback gNoCallback;
extern int gTypeInfoCDisplayObject;
extern int typeinfo_CDisplayObjectFade;
SceneFade *__dynamic_cast(SceneFade *, int *, int *, int);

/* SHIP_CB_FADE_IN_DONE, the fade's `done` after a page faded in: puts the
 * fade's engines back to 48 (its value at construction) and clears
 * `done`. */
void FinishShipFadeIn(ShipScreen *ship, SceneFade *fade) {
    SceneFade *item = fade;
    if (item != NULL) {
        item = __dynamic_cast(item, &gTypeInfoCDisplayObject, &typeinfo_CDisplayObjectFade, -1);
    }
    if (item == NULL) {
        return;
    }
    item->engines = GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE;
    item->done = gNoCallback;
}
