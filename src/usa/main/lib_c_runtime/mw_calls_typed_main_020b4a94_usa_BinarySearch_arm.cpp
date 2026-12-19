/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BinarySearch main_020b4a94_usa_BinarySearch
/* NAMES END */
#include "wwdiy/nitro_libs.h"

/* The entry of the exception table for the function that holds `address`, or
 * NULL. Bit 0 of the size is a flag. */
extern "C" ExceptionTableEntry *BinarySearch(ExceptionTableEntry *table, int count, u8 *address) {
    int low = 0;
    int high = count - 1;

    while (low <= high) {
        int middle = (low + high) >> 1;
        ExceptionTableEntry *entry = &table[middle];

        if (address < entry->start) {
            high = middle - 1;
        } else if (address > entry->start + (entry->size & ~1u)) {
            low = middle + 1;
        } else {
            return entry;
        }
    }
    return NULL;
}
