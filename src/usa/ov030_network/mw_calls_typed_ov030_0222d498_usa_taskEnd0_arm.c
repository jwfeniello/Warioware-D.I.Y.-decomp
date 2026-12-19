/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define keyboard10_taskEnd0 ov030_0222d498_usa_taskEnd0
#define keyboard10_disp target_0222d038
#define keyboard10_taskEnd1 target_0222d510
#define DWCi_CELLlGetObj target_02242408
#define gDwcUtilNumberPad target_022556c0
#define DWCi_TSKlChangeFunc target_02244c20
/* NAMES END */
#include "wwdiy/dwc_util.h"

void keyboard10_disp(int row, int y);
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
