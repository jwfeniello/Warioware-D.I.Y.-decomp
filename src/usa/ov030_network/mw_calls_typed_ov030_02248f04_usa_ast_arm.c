/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define nd_getNchar ov030_02248f04_usa_ast
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Takes the next `count` characters of a text, filled up with 0 after its
 * end. Returns how many there were. */
int nd_getNchar(u8 *group, const u8 *text, int count)
{
    int i;
    int taken;
    s8 *to;
    const s8 *from;
    s8 character;

    to = (s8 *)group;
    from = (const s8 *)text;
    taken = 0;
    i = 0;
    if (count > 0) {
        do {
            character = *from;
            if (!(character == 0)) {
                taken += 1;
                from += 1;
                *to = character;
                to += 1;
            } else {
                *to = 0;
                to += 1;
            }
            i = i + 1;
        } while (i < count);
    }
    return taken;
}
