#include "wwdiy/dwc_util.h"
#include "wwdiy/decls/ov030_network.h"

void keyboard10_taskEnd1(DwcUtilTask *task);

/* Where a sprite is. */
static inline void getPos(const DwcUtilSprite *sprite, u32 *x, u32 *y) {
    *x = DWC_UTIL_SPRITE_X(sprite);
    *y = DWC_UTIL_SPRITE_Y(sprite);
}

/* The number pad leaves one row after another: the row of the buttons moves
 * down out of the screen, then row 3 starts. */
void keyboard10_taskEnd0(DwcUtilTask *task) {
    int x, y;
    DwcUtilSprite *sprite = DWCi_CELLlGetObj(gDwcUtilNumberPad->buttons[0], 0);

    getPos(sprite, (u32 *)&x, (u32 *)&y);
    y += 12;
    keyboard10_disp(4, y);
    if (y >= 192)
        DWCi_TSKlChangeFunc(task, keyboard10_taskEnd1);
}
