#include "wwdiy/dwc_core.h"

extern char str_ALLOC_buf_buffer[];

/* Makes an empty buffer; returns 0 without memory. */
s32 DWCi_Http_AllocBuffer(HttpWork *http, HttpBuffer *buffer, s32 size) {
    DwcAlloc alloc = http->param.alloc;

    if (size == 0)
        return 0;
    buffer->base = alloc(str_ALLOC_buf_buffer, size);
    if (buffer->base == 0)
        return 0;
    buffer->pos = buffer->base;
    buffer->capacity = size;
    buffer->end = buffer->base + buffer->capacity;
    return 1;
}
