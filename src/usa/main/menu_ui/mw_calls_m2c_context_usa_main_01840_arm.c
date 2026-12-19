/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LayoutCaseView main_02041bbc_usa_context
#define LayoutCaseFront target_02041be4
#define LayoutCaseBack target_02042078
/* NAMES END */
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
