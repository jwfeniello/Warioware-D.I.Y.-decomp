/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetItemStatus main_0202a48c_usa_game_accessor
/* NAMES END */
#include "wwdiy/save.h"

/* Returns the status (ITEM_*) of built-in item `item` of kind `kind`. */
int GetItemStatus(SaveRecord *save, int kind, int item) {
    return save->itemStatus[kind][item];
}
