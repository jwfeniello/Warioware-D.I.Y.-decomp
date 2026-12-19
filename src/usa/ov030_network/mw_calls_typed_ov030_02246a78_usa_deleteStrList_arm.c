/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NHTTPi_deleteStrList ov030_02246a78_usa_deleteStrList
#define gNhttpFree target_02255858
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Frees a ring of header fields or post values. */
void NHTTPi_deleteStrList(HttpField *list)
{
    if (!list)
        return;
    do {
        HttpField *item = list->prev;
        if (list != item) {
            HttpField *prev = item->prev;
            gNhttpFree(item);
            list->prev = prev;
        } else {
            gNhttpFree(list);
            list = 0;
        }
    } while (list);
}
