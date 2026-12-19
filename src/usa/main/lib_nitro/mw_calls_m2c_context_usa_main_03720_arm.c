/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GXS_LoadOAM main_020919dc_usa_context
#define GX_LoadOAM main_02091988_usa_context
#define gGXDefaultDma target_020c7cac
#define MI_DmaCopy32 target_02094f6c
#define MIi_CpuCopy32 target_02095540
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern void MI_DmaCopy32(int channel, const void *source, u32 destination, u32 size);
extern void MIi_CpuCopy32(const void *source, u32 destination, u32 size);
extern int gGXDefaultDma;          /* DMA channel of these functions, -1 for none */

#define DMA32_MINIMUM 0x30         /* up to this size the CPU copies */
#define OAM_MAIN 0x07000000
#define OAM_SUB 0x07000400

/* Copies sprites and their rotation/scaling sets into the OAM of the sub
 * screen. */
void GXS_LoadOAM(const void *source, u32 offset, u32 size) {
    if (gGXDefaultDma != -1 && size > DMA32_MINIMUM) {
        MI_DmaCopy32(gGXDefaultDma, source, offset + OAM_SUB, size);
        return;
    }
    MIi_CpuCopy32(source, offset + OAM_SUB, size);
}

/* The same for the main screen. */
void GX_LoadOAM(const void *source, u32 offset, u32 size) {
    if (gGXDefaultDma != -1 && size > DMA32_MINIMUM) {
        MI_DmaCopy32(gGXDefaultDma, source, offset + OAM_MAIN, size);
        return;
    }
    MIi_CpuCopy32(source, offset + OAM_MAIN, size);
}
