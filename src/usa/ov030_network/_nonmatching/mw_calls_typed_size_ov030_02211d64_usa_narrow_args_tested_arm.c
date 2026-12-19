/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_Http_AllocBuffer ov030_02211d64_usa_narrow_args
#define str_ALLOC_buf_buffer target_0224f5f0
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern char str_ALLOC_buf_buffer[];

/* Makes an empty buffer; returns 0 without memory. */
s32 DWCi_Http_AllocBuffer(HttpWork *http, HttpBuffer *buffer, s32 size) {
    char *memory;

    if (size == 0) {
        return 0;
    }
    memory = http->param.alloc(str_ALLOC_buf_buffer, size);
    buffer->base = memory;
    if (memory == 0) {
        return 0;
    }
    buffer->pos = memory;
    buffer->capacity = size;
    buffer->end = buffer->base + size;
    return 1;
}
