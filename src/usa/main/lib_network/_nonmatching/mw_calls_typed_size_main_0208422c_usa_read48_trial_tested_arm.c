/* SSL: big numbers. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define get48bits_3 main_0208422c_usa_read48
/* NAMES END */
#include "wwdiy/net_stack.h"

/* Three digits, going down from `digit`, as one number. Draft: not retail's
 * code. */
unsigned long long get48bits_3(volatile const u16 *digit) {
    u32 high = *digit--;
    u32 middle = *digit--;
    u32 low = *digit--;
    return ((unsigned long long)high << 32) | (low | (middle << 16));
}
