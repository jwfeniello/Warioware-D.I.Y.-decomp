/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NHTTPi_getHeaderValue ov030_02246db0_usa_GetHeaderValue
#define NHTTPi_findNextLineHdrRecvBuf target_02246144
#define NHTTPi_compareTokenN_HdrRecvBuf target_02246284
#define NHTTPi_skipSpaceHdrRecvBuf target_02246214
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Finds a header field after the status line. Returns the length of its value
 * (*valuePosition says where it is), or -1. */
extern "C" int NHTTPi_getHeaderValue(HttpResponse *response, const void *label, int *valuePosition)
{
    int colon;
    int position = NHTTPi_findNextLineHdrRecvBuf(response, 12, response->headerLength, &colon);
    while (position > 0) {
        int next = NHTTPi_findNextLineHdrRecvBuf(response, position, response->headerLength, &colon);
        if (colon > 0 && !NHTTPi_compareTokenN_HdrRecvBuf(response, position, colon, label, 0)) {
            if (colon + 1 < *(volatile int *)&response->headerLength) {
                int end = NHTTPi_findNextLineHdrRecvBuf(response, colon + 1, response->headerLength, 0);
                if (end <= 0)
                    end = response->headerLength;
                else if (end < 2)
                    return -1;
                else
                    end -= 2;
                int start = NHTTPi_skipSpaceHdrRecvBuf(response, colon + 1, end);
                if (start < 0)
                    start = end;
                *valuePosition = start;
                return end - start;
            } else
                return 0;
        }
        position = next;
    }
    return -1;
}
