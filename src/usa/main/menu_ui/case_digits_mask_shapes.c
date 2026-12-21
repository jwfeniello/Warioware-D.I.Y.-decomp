#include "wwdiy/menu_ui.h"
typedef unsigned short u16;

int LinearInterpolate(int x, int start, int end, int first, int last);
void SetControlVisibility(void *control, int visible);
void RestartSpriteImageAnimation(MenuSprite *sprite);
void ClearMaskRows(MenuMask *mask);
void SetMaskRowPair(MenuMask *mask, int distance, int x, int y, int halfWidth);
int FX_Sqrt(int value);                    /* 20.12 */

/* Places the three digits of a record's length on its sleeve: the minutes,
 * then, after a gap, the tens and ones of the seconds. */
void PlaceCaseLengthDigits(CreationCase *box, MenuSprite *minutes, MenuSprite *tens,
                                MenuSprite *ones) {
    if (minutes != 0) {
        minutes->x = 128;
        minutes->y = 84;
    }
    if (tens != 0) {
        tens->x = 144;
        tens->y = 84;
    }
    if (ones != 0) {
        ones->x = 153;
        ones->y = 84;
    }
}

#define BALLOON_SPRITES_F18 3              /* TutorialBalloon.spritesF18 */

/* Shows the tutorial's three-sprite group (groupE40) at (x, y) and starts
 * its animations again. A script uses it to point at a control: the caller
 * passes the control's position, 16 pixels to the right and up. */
void ShowBalloonPointerAt(TutorialBalloon *balloon, short x, short y) {
    int i;

    balloon->groupE40.x = x;
    balloon->groupE40.y = y;
    SetControlVisibility(&balloon->groupE40, 1);
    for (i = 0; i < BALLOON_SPRITES_F18; ++i) {
        RestartSpriteImageAnimation(&balloon->spritesF18[i]);
    }
}

/* Ends the balloon's text line: unless the pen is at the start of a line
 * already, moves it to the start of the next one, 13 pixels down. */
void EndBalloonTextLine(TutorialBalloon *balloon) {
    if (balloon->penX > balloon->penStartX) {
        balloon->penX = balloon->penStartX;
        balloon->penY += 13;
    }
}

/* Draws a circle around (x, y) into the mask's rows (MASK_SHAPE_CIRCLE):
 * the rows i above and below the centre are sqrt(radius^2 - i^2) wide to
 * each side. */
void DrawMaskCircle(MenuMask *mask, int x, int y, int radius) {
    int i;

    ClearMaskRows(mask);
    for (i = 0; i < radius; ++i) {
        int halfWidth = FX_Sqrt((radius * radius - i * i) << 12);
        SetMaskRowPair(mask, i, x, y, (u16)(halfWidth / 4096));
    }
}

/* Draws a diamond around (x, y) into the mask's rows (MASK_SHAPE_DIAMOND): full
 * width at the centre, down to a point `halfHeight` rows above and below. */
void DrawMaskDiamond(MenuMask *mask, int x, int y, int halfWidth, u16 halfHeight) {
    int i;

    ClearMaskRows(mask);
    for (i = 0; i < halfHeight; ++i) {
        u16 rowHalfWidth = LinearInterpolate(i, 0, halfHeight, halfWidth, 1);
        SetMaskRowPair(mask, i, x, y, rowHalfWidth);
    }
}

/* Draws a rectangle around (x, y) into the mask's rows (MASK_SHAPE_RECT). */
void DrawMaskRect(MenuMask *mask, int x, int y, int halfWidth, u16 halfHeight) {
    int i;

    ClearMaskRows(mask);
    for (i = 0; i < halfHeight; ++i) {
        SetMaskRowPair(mask, i, x, y, halfWidth);
    }
}
