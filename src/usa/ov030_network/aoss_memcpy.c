#include "wwdiy/dwc_core.h"

void MI_CpuCopy8(const void *, u32, u32);

void AOSS_Memcpy(void *out, const void *src, s32 size) {
    MI_CpuCopy8(src, (u32) out, (u32) size);
}
