#include "wwdiy/dwc_util.h"

extern "C" {
/* The number pad's layout. The compiler lays constants out by size, and equal
 * sizes by their order here, so this order gives the ROM's. */
extern const DwcUtilPoint sButtonPositions[2] = {{4, 170}, {132, 170}};
extern const DwcUtilPoint sButtonSize = {120, 18};
extern const DwcUtilPoint sKeySize = {28, 20};
extern const DwcUtilPoint sKeyPositions[10] = {
    {82, 76}, {114, 76}, {146, 76},
    {82, 99}, {114, 99}, {146, 99},
    {82, 122}, {114, 122}, {146, 122},
    {82, 145},
};
extern const DwcUtilPoint sKeyGap = {12, 4};
extern const DwcUtilPoint sArrowPositions[2] = {{114, 145}, {146, 145}};
extern const DwcUtilPoint sArrowSize = {28, 20};

static inline void ShowSprite(DwcUtilSprite *sprite) {
    sprite->position &= DWC_UTIL_SPRITE_SHOWN;
}

static inline void MoveSprite(DwcUtilSprite *sprite, int x, int y) {
    sprite->position = (sprite->position & 0xFE00FF00) | (y & 0xFF) | ((x & 0x1FF) << 16);
}

/* Puts a row of the number pad at a height: rows 0-3 the keys, with the
 * digits and the arrows on them, row 4 the two buttons. */
void keyboard10_disp(int row, int y) {
    int key;
    int i;
    /* How many of each the five rows have. */
    u8 keys[5] = {3, 3, 3, 1, 0};
    u8 arrows[5] = {0, 0, 0, 2, 0};
    u8 buttons[5] = {0, 0, 0, 0, 2};

    key = row * 3;
    for (i = 0; i < keys[row]; i++, key++) {
        ShowSprite(gDwcUtilNumberPad->keys[key]);
        MoveSprite(gDwcUtilNumberPad->keys[key], sKeyPositions[key].x, y);
    }
    if (row < 4)
        DWCi_FNTlDisp(gDwcUtilNumberPad->rowTexts[row], sKeyPositions[row * 3].x, y,
                      gDwcUtilNumberPad->rowCells[row], 2);
    for (i = 0; i < arrows[row]; i++) {
        ShowSprite(gDwcUtilNumberPad->arrows[i]);
        MoveSprite(gDwcUtilNumberPad->arrows[i], sArrowPositions[i].x, y);
    }
    for (i = 0; i < buttons[row]; i++) {
        DWCi_CELLlSetEffect(gDwcUtilNumberPad->buttons[i], -1, 0, 0);
        DWCi_CELLlSetPosition(gDwcUtilNumberPad->buttons[i], -1, sButtonPositions[i].x, y);
    }
}
}
