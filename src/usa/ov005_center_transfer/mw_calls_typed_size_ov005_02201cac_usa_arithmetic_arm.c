/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowCaseTurnButton ov005_02201cac_usa_arithmetic
#define SetControlVisibility target_0200ea20
#define IsInStore target_021ea9f4
#define JumpObjectMotionToEnd target_0200e360
#define SetMotionReverse target_0200ee2c
#define SetEntryAnimation target_02011960
/* NAMES END */
#include "wwdiy/center_exchange.h"
void JumpObjectMotionToEnd();
void SetControlVisibility();
void SetMotionReverse();
void SetEntryAnimation();
int IsInStore();

/* Slides the button that turns the case over (titleSprites[1], or [2] with the
 * NinSoft Store's graphics) in or out, or puts it there at once. */
void ShowCaseTurnButton(CenterScene *scene, int shown, int atOnce) {
    int offset;
    int unused;
    int inCenter;
    int i;
    void *sprites = scene->titleSprites;

    i = 1;
    do {
        offset = i * (int) sizeof(MenuSprite);
        SetMotionReverse(((void *) scene->titleSprites) + offset, shown);
        if (atOnce != 0) {
            JumpObjectMotionToEnd(((void *) scene->titleSprites) + offset);
        }
        if (shown == 0) {
            SetEntryAnimation(((void *) scene->titleSprites) + offset, 0, 0);
        }
        i += 1;
    } while (i < 3);
    if (IsInStore(scene) == 0) {
        inCenter = 1;
    } else {
        inCenter = 0;
    }
    SetControlVisibility((int) &scene->titleSprites[1], inCenter);
    SetControlVisibility((int) &scene->titleSprites[2], IsInStore(scene));
}
