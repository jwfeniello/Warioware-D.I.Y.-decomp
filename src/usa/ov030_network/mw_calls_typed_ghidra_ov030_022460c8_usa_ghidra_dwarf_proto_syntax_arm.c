/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define getcharFromHdrRecvBuf ov030_022460c8_usa_ghidra_dwarf_proto_syntax
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* The next character of the header; *block and *index are its place. */
int getcharFromHdrRecvBuf(HttpResponse *response, HttpHeaderBlock **block, int *index)
{
    int i;

    if (*block == 0) {
        i = *index;
        if (i < HTTP_HEADER_FIRST) {
            *index = i + 1;
            return response->header[i];
        }
        *index = 0;
        *block = response->extraHeader;
    } else if (*index == HTTP_HEADER_BLOCK) {
        *index = 0;
        *block = (*block)->next;
    }
    i = *index;
    *index = i + 1;
    return (*block)->data[i];
}
