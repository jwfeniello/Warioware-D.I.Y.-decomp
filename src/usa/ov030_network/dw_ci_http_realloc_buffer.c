#include "wwdiy/dwc_core.h"
#include "wwdiy/decls/main_lib_nitro.h"
#include "wwdiy/decls/ov030_network.h"

extern char str_ALLOC_newptr[];

/* Makes a buffer `more` bytes larger; returns 0 without memory. */
s32 DWCi_Http_ReallocBuffer(HttpWork *http, HttpBuffer *buffer, s32 more) {
    DwcFree release;
    char *newBase;

    release = http->param.release;
    DwcAlloc allocate = http->param.alloc;
    if (more <= 0) {
        return 0;
    }
    newBase = allocate(str_ALLOC_newptr, buffer->capacity + more);
    if (newBase == NULL) {
        return 0;
    }
    MI_CpuCopy8(buffer->base, newBase, buffer->capacity);
    release(str_FREE_buf_buffer, buffer->base, 0);
    if (newBase == NULL) {
        return 0;
    }
    buffer->pos = buffer->pos + (newBase - buffer->base);
    buffer->capacity = buffer->capacity + more;
    buffer->base = newBase;
    buffer->end = &newBase[buffer->capacity];
    return 1;
}
