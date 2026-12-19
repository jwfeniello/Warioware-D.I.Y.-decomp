/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_Http_ReallocBuffer ov030_02211dfc_usa_field_widths
#define MI_CpuCopy8 target_020956d8
#define str_FREE_buf_buffer target_0224f604
#define str_ALLOC_newptr target_0224f618
/* NAMES END */
#include "wwdiy/dwc_core.h"

void MI_CpuCopy8();
extern char str_FREE_buf_buffer[];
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
