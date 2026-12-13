/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetEntryPointFromTableB main_020423f4_usa_coord_state
/* NAMES END */
#include "wwdiy/menu_ui.h"
/* x and y per kind. */
extern const short target_020b80b6[];
extern const short target_020b809e[];

/* Moves the case to its kind's position from a second table (used by
 * overlays). */
void SetEntryPointFromTableB(CreationCase *box) {
    int kind = box->kind;
    box->list.x = target_020b80b6[kind];
    box->list.y = target_020b809e[kind];
}
