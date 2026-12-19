/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NHTTPi_compareTokenN_HdrRecvBuf ov030_02246284_usa_CompareHeaderToken
#define getcharFromHdrRecvBuf target_022460c8
#define setupGetcharFromHdrRecvBuf target_0224606c
/* NAMES END */
#include "wwdiy/dwc_move.h"

#define LOWER(c) ((c) >= 'A' && (c) <= 'Z' ? (c) + 32 : (c))

/* Compares a piece of the header with `token`, without regard to case, up to
 * a space or `delimiter`. Returns 0 when they are the same, else -1. */
extern "C" int NHTTPi_compareTokenN_HdrRecvBuf(HttpResponse *response, int position, int end,
                                               const void *text, int delimiter)
{
    const s8 *token = (const s8 *)text;
    HttpHeaderBlock *block;
    int index;
    if (position < end) {
        setupGetcharFromHdrRecvBuf(response, position, &block, &index);
        int character = getcharFromHdrRecvBuf(response, &block, &index);
        while (LOWER(character) == LOWER(*token)) {
            if (!*token || *token == ' ' || *token == delimiter || position == end - 1)
                return 0;
            character = getcharFromHdrRecvBuf(response, &block, &index);
            ++position;
            ++token;
        }
    }
    return -1;
}
