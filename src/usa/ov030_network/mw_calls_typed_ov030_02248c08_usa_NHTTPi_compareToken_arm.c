/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NHTTPi_compareToken ov030_02248c08_usa_NHTTPi_compareToken
/* NAMES END */
#include "wwdiy/dwc_move.h"

#define LOWER(c) ((((c) >= 'A' && (c) <= 'Z')) ? ((c) + 32) : (c))

/* Compares two words without regard to case; 0 when they are the same. */
int NHTTPi_compareToken(const void *leftText, const void *rightText)
{
    const s8 *left = leftText;
    const s8 *right = rightText;
    while (LOWER(*left) == LOWER(*right)) {
        if (!*left || *left == ' ')
            return 0;
        ++left;
        ++right;
    }
    return -1;
}
