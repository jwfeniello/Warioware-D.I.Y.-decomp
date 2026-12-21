#include "wwdiy/dwc_util.h"

extern "C" {
/* How many of something each of the five rows has. */
struct RowCounts {
    u8 count[5];
};
/* From the size of a key at 0x0224e8d4 on. */
struct NumberPadLayout {
    char unused00[16];
    RowCounts buttons, keys, arrows;
};
extern NumberPadLayout gNumberPadRowCounts;
extern u16 gNumberPadKeyPositions[], gNumberPadArrowPositions[], gNumberPadButtonPositions[];

/* Puts a row of the number pad at a height: rows 0-3 the keys, with the
 * digits and the arrows on them, row 4 the two buttons. */
void keyboard10_disp(int row, int y) {
    RowCounts keys = gNumberPadRowCounts.keys, arrows = gNumberPadRowCounts.arrows,
         buttons = gNumberPadRowCounts.buttons;
    int first = row * 3;
    for (int i = 0; i < keys.count[row]; i++) {
        int key = first + i;
        unsigned x = gNumberPadKeyPositions[key * 2];
        gDwcUtilNumberPad->keys[key]->position &= DWC_UTIL_SPRITE_SHOWN;
        gDwcUtilNumberPad->keys[key]->position =
            (gDwcUtilNumberPad->keys[key]->position & 0xfe00ff00) | (y & 255) | ((x & 511) << 16);
    }
    if (row < 4)
        DWCi_FNTlDisp(gDwcUtilNumberPad->rowTexts[row], gNumberPadKeyPositions[first * 2], y,
                      ((DwcUtilCells **)gDwcUtilNumberPad)[row + 18], 2);     /* rowCells[row] */
    for (int i = 0; i < arrows.count[row]; i++) {
        unsigned x = gNumberPadArrowPositions[i * 2];
        gDwcUtilNumberPad->arrows[i]->position &= DWC_UTIL_SPRITE_SHOWN;
        gDwcUtilNumberPad->arrows[i]->position =
            (gDwcUtilNumberPad->arrows[i]->position & 0xfe00ff00) | (y & 255) | ((x & 511) << 16);
    }
    for (int i = 0; i < buttons.count[row]; i++) {
        DWCi_CELLlSetEffect(gDwcUtilNumberPad->buttons[i], -1, 0, 0);
        DWCi_CELLlSetPosition(gDwcUtilNumberPad->buttons[i], -1, gNumberPadButtonPositions[i * 2], y);
    }
}

}
