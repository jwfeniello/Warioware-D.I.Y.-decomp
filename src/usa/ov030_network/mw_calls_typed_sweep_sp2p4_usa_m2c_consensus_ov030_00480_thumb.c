/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AOSS_Memcpy ov030_02224ea4_usa_m2c_consensus_sweep_sp2p4_natural
#define MI_CpuCopy8 target_020956d8
/* NAMES END */
#include "wwdiy/dwc_core.h"

void MI_CpuCopy8(const void *, u32, u32);

void AOSS_Memcpy(void *out, const void *src, s32 size) {
    MI_CpuCopy8(src, (u32) out, (u32) size);
}
