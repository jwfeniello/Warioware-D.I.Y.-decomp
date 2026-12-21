#include "wwdiy/menu_ui.h"

extern int gCaseBackDigitX;        /* the x of the six digits, short[6] */
#define BACK_DATE_X(i) (*(short *)((unsigned char *)&gCaseBackDigitX + (i) * 2))
#define BACK_DATE_Y 16

/* Places digit `i` of the date on the back of the case. */
void PlaceCaseBackDigit(int box, int i, MenuSprite *digit) {
    if (digit == 0) {
        return;
    }
    if (i < 0) {
        return;
    }
    if (i >= CASE_BACK_SPRITES) {
        return;
    }
    digit->x = BACK_DATE_X(i);
    digit->y = BACK_DATE_Y;
}
