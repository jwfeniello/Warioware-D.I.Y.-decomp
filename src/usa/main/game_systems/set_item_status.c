#include "wwdiy/save.h"

/* Sets the status (ITEM_*) of built-in item `item` of kind `kind`. */
void SetItemStatus(SaveRecord *save, int kind, int item, unsigned char status) {
    save->itemStatus[kind][item] = status;
}
