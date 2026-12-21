#include "wwdiy/menu_ui.h"
/* x and y per kind. */
extern const short SetEntryPointFromTableB_data_020b80b6[];
extern const short SetEntryPointFromTableB_data_020b809e[];

/* Moves the case to its kind's position from a second table (used by
 * overlays). */
void SetEntryPointFromTableB(CreationCase *box) {
    int kind = box->kind;
    box->list.x = SetEntryPointFromTableB_data_020b80b6[kind];
    box->list.y = SetEntryPointFromTableB_data_020b809e[kind];
}
