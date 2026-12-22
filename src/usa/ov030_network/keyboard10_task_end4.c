#include "wwdiy/dwc_util.h"
#include "wwdiy/decls/ov030_network.h"

void keyboard10_taskEnd5(DwcUtilTask *task);

/* Where a sprite is. */
static inline void getPos(const DwcUtilSprite *sprite, u32 *x, u32 *y) {
    *x = DWC_UTIL_SPRITE_X(sprite);
    *y = DWC_UTIL_SPRITE_Y(sprite);
}

/* Task: row 0 of the number pad moves down out of the screen, then the rest is freed. */
void keyboard10_taskEnd4(DwcUtilTask *task) {
    int x, y;

    getPos(gDwcUtilNumberPad->keys[0], (u32 *)&x, (u32 *)&y);
    y += 12;
    keyboard10_disp(0, y);
    if (y >= 192)
        DWCi_TSKlChangeFunc(task, keyboard10_taskEnd5);
}
