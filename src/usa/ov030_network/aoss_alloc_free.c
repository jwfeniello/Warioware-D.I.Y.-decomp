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
