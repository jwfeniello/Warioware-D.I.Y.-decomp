/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NHTTPi_addHdrList ov030_02245a7c_usa_AddHeaderList
#define NHTTPi_compareToken target_02248c08
#define gNhttpAlloc target_02255854
#define gNhttpError target_02255850
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Adds a field to a ring of header fields or post values, or changes it when
 * the label is there already. Returns 0 without memory. */
extern "C" int NHTTPi_addHdrList(HttpField **list, char *label, char *value, int size)
{
    HttpField *first = *list;
    int found = 0;
    HttpField *field;
    if (first) {
        field = first;
        if (NHTTPi_compareToken(label, field->label)) {
            field = first->next;
            if (field != *list)
                do {
                    if (!NHTTPi_compareToken(label, field->label)) {
                        found = 1;
                        break;
                    }
                    field = field->next;
                } while (field != *list);
        } else
            found = 1;
    }
    if (found)
        field->value = value;
    else {
        field = (HttpField *)gNhttpAlloc(size, 4);
        switch ((int)field) { /* an `if` compiles differently */
        case 0:
            gNhttpError = NHTTP_ERROR_MEMORY;
            return 0;
        }
        field->label = label;
        field->value = value;
        field->length = 0;
        field->isBinary = 0;
        if (!*list) {
            field->next = field;
            field->prev = field;
            *list = field;
        } else {
            field->prev = (*list)->prev;
            field->next = *list;
            (*list)->prev->next = field;
            (*list)->prev = field;
        }
    }
    return 1;
}
