/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define keyboard10_taskStart1 ov030_0222c69c_usa_taskStart1
#define keyboard10_disp target_0222d038
#define keyboard10_taskStart2 target_0222c720
#define gDwcUtilNumberPad target_022556c0
#define DWCi_TSKlChangeFunc target_02244c20
/* NAMES END */
#include "wwdiy/dwc_util.h"

void keyboard10_disp(int row, int y);
void keyboard10_taskStart2(DwcUtilTask *task);

/* Where a sprite is. */
static inline void getPos(const DwcUtilSprite *sprite, u32 *x, u32 *y) {
    *x = DWC_UTIL_SPRITE_X(sprite);
    *y = DWC_UTIL_SPRITE_Y(sprite);
}

/* Task: row 1 moves up to its place, then row 2 starts. */
void keyboard10_taskStart1(DwcUtilTask *task) {
    int x, y;

    getPos(gDwcUtilNumberPad->keys[3], (u32 *)&x, (u32 *)&y);
    y -= 12;
    if (y > 99) {
        keyboard10_disp(1, y);
        return;
    }
    keyboard10_disp(1, 99);
    keyboard10_disp(2, 192);
    DWCi_TSKlChangeFunc(task, keyboard10_taskStart2);
}
