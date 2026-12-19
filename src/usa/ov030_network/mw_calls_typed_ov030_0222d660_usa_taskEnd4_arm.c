/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define keyboard10_taskEnd4 ov030_0222d660_usa_taskEnd4
#define keyboard10_disp target_0222d038
#define keyboard10_taskEnd5 target_0222d6d0
#define gDwcUtilNumberPad target_022556c0
#define DWCi_TSKlChangeFunc target_02244c20
/* NAMES END */
#include "wwdiy/dwc_util.h"

void keyboard10_disp(int row, int y);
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
