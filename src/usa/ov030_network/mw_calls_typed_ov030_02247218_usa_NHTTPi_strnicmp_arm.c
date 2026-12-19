/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NHTTPi_strnicmp ov030_02247218_usa_NHTTPi_strnicmp
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Compares at most `count` characters without regard to case. Returns 0 when
 * they are the same, else how many were left. */
int NHTTPi_strnicmp(const void *leftText, const void *rightText, int count)
{
    const s8 *left = leftText;
    const s8 *right = rightText;
    int b, a;
    while (count > 0) {
        a = *left++;
        b = *right++;
        if (!a || !b) {
            if (!a && !b)
                count = 0;
            break;
        }
        if (b >= 'A' && b <= 'Z')
            b += 'a' - 'A';
        if (a >= 'A' && a <= 'Z')
            a += 'a' - 'A';
        if (a != b)
            break;
        --count;
    }
    return count;
}
