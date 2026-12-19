/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define keyboard10_taskStart0 ov030_0222c618_usa_taskStart0
#define keyboard10_disp target_0222d038
#define keyboard10_taskStart1 target_0222c69c
#define gDwcUtilNumberPad target_022556c0
#define DWCi_TSKlChangeFunc target_02244c20
/* NAMES END */
#include "wwdiy/dwc_util.h"

void keyboard10_disp(int row, int y);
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
