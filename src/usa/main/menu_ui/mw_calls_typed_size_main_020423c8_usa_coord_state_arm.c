/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlaceCase main_020423c8_usa_coord_state
/* NAMES END */
#include "wwdiy/menu_ui.h"
/* x and y per kind. */
extern const short target_020b8098[];
extern const short target_020b8074[];

/* Moves the case to its kind's position (the package layout's). */
void PlaceCase(CreationCase *box) {
    int kind = box->kind;
    box->list.x = target_020b8098[kind];
    box->list.y = target_020b8074[kind];
}
