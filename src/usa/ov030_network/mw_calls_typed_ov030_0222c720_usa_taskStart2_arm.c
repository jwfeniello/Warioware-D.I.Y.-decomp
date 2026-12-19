/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define keyboard10_taskStart2 ov030_0222c720_usa_taskStart2
#define keyboard10_disp target_0222d038
#define keyboard10_taskStart3 target_0222c7a4
#define gDwcUtilNumberPad target_022556c0
#define DWCi_TSKlChangeFunc target_02244c20
/* NAMES END */
#include "wwdiy/dwc_util.h"

void keyboard10_disp(int row, int y);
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
