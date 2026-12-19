/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateShelfPageArrows main_0203fe00_usa_m2c_consensus_sweep_sp2p4_natural
#define GetDisplayObjectX target_0200eed4
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "wwdiy/menu_ui.h"

short GetDisplayObjectX(MenuList *);
void SetControlVisibility(MenuSprite *, int);

/* Shows the shelf's previous and next arrows while there is a page on that
 * side of the strip. */
void UpdateShelfPageArrows(Shelf *shelf) {
    int previous;
    int next;

    if (GetDisplayObjectX(&shelf->strip) != 0) {
        previous = 1;
    } else {
        previous = 0;
    }
    SetControlVisibility(&shelf->buttons[SHELF_BUTTON_PREVIOUS], previous);
    if (((shelf->pageCount - 1) * -SHELF_PAGE_WIDTH) != GetDisplayObjectX(&shelf->strip)) {
        next = 1;
    } else {
        next = 0;
    }
    SetControlVisibility(&shelf->buttons[SHELF_BUTTON_NEXT], next);
}
