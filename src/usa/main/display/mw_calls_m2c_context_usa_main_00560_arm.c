/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructDisplayFade main_02011f90_usa_context
#define ConstructDisplayObject target_0200dc94
#define SetControlVisibility target_0200ea20
#define gDisplayFadeVtable target_020c064c
/* NAMES END */
#include "wwdiy/display.h"

void ConstructDisplayObject();
void SetControlVisibility();
extern int gDisplayFadeVtable;                /* CDisplayObjectFade's vtable */

#define DEFAULT_FADE_FRAMES 16

/* CDisplayObjectFade's constructor: a fade of both screens to or from black,
 * not running and hidden; StartDisplayFade starts it. While it is shown it
 * takes every touch. */
DisplayFade *ConstructDisplayFade(DisplayFade *fade) {
    ConstructDisplayObject(fade);
    *(int **)fade = &gDisplayFadeVtable;
    fade->screens = DISPLAY_FADE_BOTH;
    fade->mode = DISPLAY_FADE_NONE;
    fade->duration = DEFAULT_FADE_FRAMES;
    fade->hold = 0;
    fade->toBlack = 1;
    SetControlVisibility(fade, 0);
    fade->object.flags21.blocksTouch = 1;
    return fade;
}
