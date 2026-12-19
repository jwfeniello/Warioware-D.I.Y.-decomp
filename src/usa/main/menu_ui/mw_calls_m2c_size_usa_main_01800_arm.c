/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FindShelfSlotUnderPen main_020403e4_usa_m2c
#define FinishShelfItemMoves main_020402d4_usa_m2c
#define MoveShelfSprite9534ToTouch target_02040520
#define ClampInt_0203e654 target_0203e654
#define JumpObjectMotionToEnd target_0200e360
#define _s32_div_f target_020b3f68
/* NAMES END */
#include "wwdiy/menu_ui.h"

void JumpObjectMotionToEnd();
void ClampInt_0203e654();
int MoveShelfSprite9534ToTouch();
int _s32_div_f();

/* The touch is turned into a column and a row counted from ten slots left
 * of and above the first one, so that the divisions are of positive
 * numbers. */
#define SLOT_BIAS 10
#define SLOT_COLUMN(x) (((x) + 0x121) / 32)  /* 32 * 10 + 16 - 47 */
#define SLOT_ROW_OFFSET 0x115                /* 34 * 10 + 17 - 80 */
#define SLOT_ROW_PITCH 34
#define SHELF_ROWS 3

/* The shelf slot under a touch at (x, y) while an item is dragged: a slot of
 * the page shown, or, when the pen is off the page's 6 x 3 slots, the extra
 * slot if MoveShelfSprite9534ToTouch accepts it there, else SHELF_NO_SLOT. */
int FindShelfSlotUnderPen(Shelf *shelf, short x, short y) {
    int column;
    int row;
    int columnOnPage;
    int rowQuotient;
    int rowOnPage;
    int slot4;
    int slot3;
    int slot2;
    int slot1;

    column = SLOT_COLUMN(x);
    rowQuotient = _s32_div_f(y + SLOT_ROW_OFFSET, SLOT_ROW_PITCH);
    row = rowQuotient;
    columnOnPage = column - SLOT_BIAS;
    if (columnOnPage < 0) {
        if (MoveShelfSprite9534ToTouch(shelf) != 0) {
            slot1 = SHELF_EXTRA_SLOT(shelf);
        } else {
            slot1 = SHELF_NO_SLOT;
        }
        return slot1;
    }
    if (columnOnPage > SHELF_COLUMNS - 1) {
        if (MoveShelfSprite9534ToTouch(shelf) != 0) {
            slot2 = SHELF_EXTRA_SLOT(shelf);
        } else {
            slot2 = SHELF_NO_SLOT;
        }
        return slot2;
    }
    rowOnPage = rowQuotient - SLOT_BIAS;
    if (rowOnPage < 0) {
        if (MoveShelfSprite9534ToTouch(shelf) != 0) {
            slot3 = SHELF_EXTRA_SLOT(shelf);
        } else {
            slot3 = SHELF_NO_SLOT;
        }
        return slot3;
    }
    if (rowOnPage > SHELF_ROWS - 1) {
        if (MoveShelfSprite9534ToTouch(shelf) != 0) {
            slot4 = SHELF_EXTRA_SLOT(shelf);
        } else {
            slot4 = SHELF_NO_SLOT;
        }
        return slot4;
    }
    column = columnOnPage;
    row = rowOnPage;
    ClampInt_0203e654(&column, 0, SHELF_COLUMNS - 1);
    ClampInt_0203e654(&row, 0, SHELF_ROWS - 1);
    return (row * SHELF_COLUMNS) + ((shelf->page * SHELF_PAGE_SLOTS) + column);
}

#define SHELF_MEDIA 0xE8           /* Shelf.media, added in the retail order */

/* Puts all shelf items at the end of their movements. */
void FinishShelfItemMoves(int shelf) {
    int i;

    i = 0;
    do {
        JumpObjectMotionToEnd((i * (int)sizeof(ShelfMedia)) + (shelf + SHELF_MEDIA));
        i += 1;
    } while (i < SHELF_ITEMS);
}
