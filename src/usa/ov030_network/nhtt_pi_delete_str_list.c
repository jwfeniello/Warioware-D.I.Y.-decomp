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
