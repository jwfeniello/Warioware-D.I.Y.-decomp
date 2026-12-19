/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HighlightControl ov005_02201a5c_usa_narrow_args
#define gTypeInfoCDisplayObject target_020c0544
#define __dynamic_cast target_020b6384
#define IsScreenShown target_0220286c
#define SetEntryAnimation target_02011960
#define ShowButtonStateAndPlaySound target_02037bd4_a3731669319
/* NAMES END */
#include "wwdiy/center_exchange.h"
typedef int s32;
#define gTypeInfoCSprite target_020c0588    /* the type cast to, probably CSprite's */
extern s32 gTypeInfoCDisplayObject;
extern s32 gTypeInfoCSprite;
s32 __dynamic_cast(s32 *, s32 *, s32 *, s32);
s32 IsScreenShown(CenterScene *);       /* the screen is shown, no fade */
void SetEntryAnimation(void *, s32 frame, s32);

/* Shows a control plain (0), chosen (1) or grey (2): with the press animation
 * and its sound if `animated` is set and the screen is shown, else at once. */
void HighlightControl(CenterScene *scene, void *control, s32 frame, s32 animated) {
    extern void ShowButtonStateAndPlaySound(void *, void *, s32, s32, s32);
    s32 last;
    void *sprite;

    sprite = control;
    if (control != 0) {
        sprite = (void *) __dynamic_cast((s32 *) control, &gTypeInfoCDisplayObject, &gTypeInfoCSprite, -1);
    }
    if ((frame != 0) && (scene->quietButtons == 0) && (animated != 0) && (IsScreenShown(scene) != 0)) {
        last = 0;
        ShowButtonStateAndPlaySound(scene, control, frame, 0, last);
        return;
    }
    SetEntryAnimation(sprite, frame, 0);
}
