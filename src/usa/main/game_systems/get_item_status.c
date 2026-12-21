#include "wwdiy/save.h"

/* Returns the status (ITEM_*) of built-in item `item` of kind `kind`. */
int GetItemStatus(SaveRecord *save, int kind, int item) {
    return save->itemStatus[kind][item];
}
