/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawComicCase main_020411f4_usa_m2c_abi_sweep_sp2p4_natural
#define DrawCaseCommonParts target_02040e78
#define SetCaseKind target_020422a8
/* NAMES END */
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
