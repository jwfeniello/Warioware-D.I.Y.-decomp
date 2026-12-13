/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsItemRowObtained main_02029620_usa_hybrid
/* NAMES END */
#include "wwdiy/save.h"

/* Returns 1 when every built-in item of row `row` (18 items) of kind `kind`
 * is obtained but not done (status 1 or 2). */
int IsItemRowObtained(SaveRecord *save, int kind, int row) {
    int i;
    u8 status;

    for (i = 0; i < SAVE_ITEM_ROW; i += 1) {
        status = save->itemStatus[kind][row * SAVE_ITEM_ROW + i];
        if (status == ITEM_NONE) {
            return 0;
        }
        if (status == ITEM_DONE) {
            return 0;
        }
    }
    return 1;
}
