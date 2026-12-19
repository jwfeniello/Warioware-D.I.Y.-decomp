/* SSL: big numbers. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define get64bits main_02084240_usa_read64
/* NAMES END */
#include "wwdiy/net_stack.h"

/* Four digits, going down from `digit`, as one number. Draft: not retail's
 * code. */
unsigned long long get64bits(const u16 *digit) {
    u32 digit3 = *digit--;
    u32 digit2 = *digit--;
    u32 digit1 = *digit--;
    u32 digit0 = *digit--;
    return ((unsigned long long)(digit2 | (digit3 << 16)) << 32) | (digit0 | (digit1 << 16));
}
