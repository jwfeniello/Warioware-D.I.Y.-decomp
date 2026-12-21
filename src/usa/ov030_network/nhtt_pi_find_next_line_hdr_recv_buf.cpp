#include "wwdiy/dwc_move.h"

/* The start of the next header line; 0 when the line at `position` is the
 * last, -1 when it has no end. *colon gets the place of its first ":". */
extern "C" int NHTTPi_findNextLineHdrRecvBuf(HttpResponse *response, int position, int end, int *colon)
{
    HttpHeaderBlock *block;
    int afterReturn = 0, index;
    if (colon)
        *colon = -1;
    if (position < end) {
        setupGetcharFromHdrRecvBuf(response, position, &block, &index);
        for (; position < end; position++) {
            int character = getcharFromHdrRecvBuf(response, &block, &index);
            if (character == ':' && colon && *colon < 0)
                *colon = position;
            if (!afterReturn) {
                if (character == '\r')
                    afterReturn = 1;
            } else {
                if (character == '\n')
                    return position == end - 1 ? 0 : position + 1;
                afterReturn = 0;
            }
        }
    }
    return -1;
}
