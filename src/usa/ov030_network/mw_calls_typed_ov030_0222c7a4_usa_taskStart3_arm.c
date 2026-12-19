/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define keyboard10_taskStart3 ov030_0222c7a4_usa_taskStart3
#define keyboard10_disp target_0222d038
#define keyboard10_taskStart4 target_0222c828
#define gDwcUtilNumberPad target_022556c0
#define DWCi_TSKlChangeFunc target_02244c20
/* NAMES END */
#include "wwdiy/dwc_util.h"

void keyboard10_disp(int row, int y);
void keyboard10_taskStart4(DwcUtilTask *task);

/* Where a sprite is. */
static inline void getPos(const DwcUtilSprite *sprite, u32 *x, u32 *y) {
    *x = DWC_UTIL_SPRITE_X(sprite);
    *y = DWC_UTIL_SPRITE_Y(sprite);
}

/* Task: row 3 moves up to its place, then the row of the buttons starts. */
void keyboard10_taskStart3(DwcUtilTask *task) {
    int x, y;

    getPos(gDwcUtilNumberPad->keys[9], (u32 *)&x, (u32 *)&y);
    y -= 12;
    if (y > 145) {
        keyboard10_disp(3, y);
        return;
    }
    keyboard10_disp(3, 145);
    keyboard10_disp(4, 192);
    DWCi_TSKlChangeFunc(task, keyboard10_taskStart4);
}
