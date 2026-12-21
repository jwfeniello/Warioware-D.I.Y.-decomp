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
