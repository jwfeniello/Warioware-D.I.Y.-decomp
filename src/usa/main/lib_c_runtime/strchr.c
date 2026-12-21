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
