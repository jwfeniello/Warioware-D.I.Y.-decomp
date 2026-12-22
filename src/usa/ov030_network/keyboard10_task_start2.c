#include "wwdiy/dwc_util.h"
#include "wwdiy/decls/ov030_network.h"

void keyboard10_taskStart3(DwcUtilTask *task);

/* Where a sprite is. */
static inline void getPos(const DwcUtilSprite *sprite, u32 *x, u32 *y) {
    *x = DWC_UTIL_SPRITE_X(sprite);
    *y = DWC_UTIL_SPRITE_Y(sprite);
}

/* Task: row 2 moves up to its place, then row 3 starts. */
void keyboard10_taskStart2(DwcUtilTask *task) {
    int x, y;

    getPos(gDwcUtilNumberPad->keys[6], (u32 *)&x, (u32 *)&y);
    y -= 12;
    if (y > 122) {
        keyboard10_disp(2, y);
        return;
    }
    keyboard10_disp(2, 122);
    keyboard10_disp(3, 192);
    DWCi_TSKlChangeFunc(task, keyboard10_taskStart3);
}
