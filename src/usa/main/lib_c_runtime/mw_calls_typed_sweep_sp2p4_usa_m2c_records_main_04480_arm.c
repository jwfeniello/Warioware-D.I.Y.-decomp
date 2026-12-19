/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define strchr main_020ab6b8_usa_m2c_records_sweep_sp2p4_byte
/* NAMES END */
#include "wwdiy/nitro_libs.h"

/* The first `wanted` in the text, or NULL. The end of the text can be looked
 * for too. */
const s8 *strchr(const s8 *text, int wanted) {
    s8 character = *text++;
    s8 target = wanted;

    while (character != 0) {
        if (character == target) {
            return text - 1;
        }
        character = *text++;
    }
    if (target != 0) {
        return NULL;
    }
    return text - 1;
}
