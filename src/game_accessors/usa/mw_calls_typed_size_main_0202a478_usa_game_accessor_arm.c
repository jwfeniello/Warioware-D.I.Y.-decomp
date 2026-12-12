/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetItemStatus main_0202a478_usa_game_accessor
/* NAMES END */
#include "wwdiy/save.h"

/* Sets the status (ITEM_*) of built-in item `item` of kind `kind`. */
void SetItemStatus(SaveRecord *save, int kind, int item, unsigned char status) {
    save->itemStatus[kind][item] = status;
}
