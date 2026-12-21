#include "wwdiy/menu_ui.h"

void LayoutCaseFront();
void LayoutCaseBack();

/* Draws the front (0, the package) or the back (1, the sales chart) of the
 * case: the values of CreationCase.view. */
void LayoutCaseView(CreationCase *box, int view) {
    switch (view) {
    case 0:
        LayoutCaseFront(box);
        return;
    case 1:
        LayoutCaseBack(box);
        return;
    }
}
