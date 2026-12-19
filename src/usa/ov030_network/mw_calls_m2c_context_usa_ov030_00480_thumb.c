/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define aoss_Alloc ov030_02224de0_usa_context
#define aoss_Free ov030_02224df8_usa_context
#define gAossFree target_02253f8c
#define gAossAlloc target_02253f80
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern void (*gAossFree)(s32);
extern s32 (*gAossAlloc)(s32);

/* The socket library's allocator during AOSS: the caller's functions. */
s32 aoss_Alloc(s32 name, s32 size) {
    if (size > 0) {
        return gAossAlloc(size);
    }
    return 0;
}

void aoss_Free(s32 name, s32 memory) {
    gAossFree(memory);
}
