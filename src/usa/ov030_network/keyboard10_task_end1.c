#include "wwdiy/dwc_util.h"
#include "wwdiy/decls/ov030_network.h"

void keyboard10_taskEnd2(DwcUtilTask *task);

/* Where a sprite is. */
static inline void getPos(const DwcUtilSprite *sprite, u32 *x, u32 *y) {
    *x = DWC_UTIL_SPRITE_X(sprite);
    *y = DWC_UTIL_SPRITE_Y(sprite);
}

/* Task: row 3 of the number pad moves down out of the screen, then row 2 starts. */
void keyboard10_taskEnd1(DwcUtilTask *task) {
    int x, y;

    getPos(gDwcUtilNumberPad->keys[9], (u32 *)&x, (u32 *)&y);
    y += 12;
    keyboard10_disp(3, y);
    if (y >= 192)
        DWCi_TSKlChangeFunc(task, keyboard10_taskEnd2);
}
