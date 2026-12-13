/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveShelfSlotCursor main_0203ff2c_usa_Function
#define SetControlVisibility target_0200ea20
#define GetShelfSlotX target_020402fc
#define GetShelfSlotY target_02040340
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetControlPositionAndRefresh target_0200ef44
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
typedef short s16;
typedef int s32;

extern "C" {
void SetControlVisibility(void *control, s32 visible);
/* The position of slot `column` of `page`: x and y (see menu_ui.h). */
s32 GetShelfSlotX(Shelf *shelf, s32 column, s32 page);
s32 GetShelfSlotY(Shelf *shelf, s32 column, s32 page);
void MoveWidgetToAbsolutePositionAlt(void *control, s32 x, s32 y, s32 frames, s32 curve);
void SetControlPositionAndRefresh(void *control, s32 x, s32 y);
}

/* Moves the slot cursor to `slot`: hidden (with the slot mark) for no slot
 * or the extra slot; otherwise it slides there if already shown or jumps
 * there, and the slot mark is put on the same spot and shown if
 * showSlotMark. */
extern "C" void MoveShelfSlotCursor(Shelf *shelf, s32 slot)
{
    if (slot == SHELF_NO_SLOT || slot == shelf->pageCount * SHELF_PAGE_SLOTS) {
        SetControlVisibility(&shelf->slotCursor, 0);
        SetControlVisibility(&shelf->slotMark, 0);
        return;
    }
    s32 page = slot / SHELF_PAGE_SLOTS;
    s32 column = slot % SHELF_PAGE_SLOTS;
    s32 x = GetShelfSlotX(shelf, column, page);
    s32 y = GetShelfSlotY(shelf, column, page);
    if (MENU_CONTROL_BITS(&shelf->slotCursor)->visible) {
        MoveWidgetToAbsolutePositionAlt(&shelf->slotCursor, x, y, 8, 4);
    } else {
        SetControlPositionAndRefresh(&shelf->slotCursor, x, y);
    }
    SetControlVisibility(&shelf->slotCursor, 1);
    shelf->slotMark.x = x;
    shelf->slotMark.y = y;
    SetControlVisibility(&shelf->slotMark, shelf->showSlotMark);
}
