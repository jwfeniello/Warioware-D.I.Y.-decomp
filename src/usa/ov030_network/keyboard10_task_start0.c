#include "wwdiy/dwc_util.h"
#include "wwdiy/decls/ov030_network.h"

void keyboard10_taskStart1(DwcUtilTask *task);

/* Where a sprite is. */
static inline void getPos(const DwcUtilSprite *sprite, u32 *x, u32 *y) {
    *x = DWC_UTIL_SPRITE_X(sprite);
    *y = DWC_UTIL_SPRITE_Y(sprite);
}

/* The number pad comes in one row after another: row 0 moves up to its
 * place, then row 1 starts from the bottom of the screen. */
void keyboard10_taskStart0(DwcUtilTask *task) {
    int x, y;

    getPos(gDwcUtilNumberPad->keys[0], (u32 *)&x, (u32 *)&y);
    y -= 12;
    if (y > 76) {
        keyboard10_disp(0, y);
        return;
    }
    keyboard10_disp(0, 76);
    keyboard10_disp(1, 192);
    DWCi_TSKlChangeFunc(task, keyboard10_taskStart1);
}
