#include "wwdiy/menu_ui.h"

extern int DrawCaseCommonParts();
void SetCaseKind();
#define CASE_KIND_COMIC 2          /* SAVE_KIND_COMIC */

/* Draws a comic's cover on the case: switches the case to the comic layout
 * if needed and draws what all kinds have. `chart` goes to dateSource. */
void DrawComicCase(CreationCase *box, void *header, int chart) {
    if (header == 0) {
        return;
    }
    box->unknown1C5 = 0;
    if (box->kind != CASE_KIND_COMIC) {
        SetCaseKind(box, CASE_KIND_COMIC);
    }
    DrawCaseCommonParts(box, header, chart);
}
