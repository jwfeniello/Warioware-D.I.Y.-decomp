#include "wwdiy/menu_ui.h"
/* x and y per kind. */
extern const short PlaceCase_data_020b8098[];
extern const short PlaceCase_data_020b8074[];

/* Moves the case to its kind's position (the package layout's). */
void PlaceCase(CreationCase *box) {
    int kind = box->kind;
    box->list.x = PlaceCase_data_020b8098[kind];
    box->list.y = PlaceCase_data_020b8074[kind];
}
