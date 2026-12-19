/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define setupGetcharFromHdrRecvBuf ov030_0224606c_usa_setupGetcharFromHdrRecvBuf
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Where header character `i` is: in the response itself (*block = 0) or in
 * one of the blocks after it. */
void setupGetcharFromHdrRecvBuf(HttpResponse *response, int i, HttpHeaderBlock **block, int *index)
{
    if (i < HTTP_HEADER_FIRST) {
        *block = 0;
        *index = i;
    } else {
        int n = (i - HTTP_HEADER_FIRST) >> 9;
        HttpHeaderBlock *p = response->extraHeader;
        while (n--)
            p = p->next;
        *block = p;
        *index = (i - HTTP_HEADER_FIRST) & (HTTP_HEADER_BLOCK - 1);
    }
}
