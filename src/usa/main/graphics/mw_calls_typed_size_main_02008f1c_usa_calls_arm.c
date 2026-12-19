/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyTilemapCells main_02008f1c_usa_calls
#define MIi_CpuCopy16 target_020954f0_a3
#define MIi_CpuCopy32 target_02095540_a3
#define MIi_CpuCopyFast target_020955c4_a3
#define MI_CpuCopy8 target_020956d8_a3
/* NAMES END */
#include "wwdiy/widget.h"

extern void MIi_CpuCopy16(int source, int *destination, int size);
extern void MIi_CpuCopy32(int *source, int *destination, int size);
extern void MIi_CpuCopyFast(unsigned int *source, int destination, unsigned int size);
extern void MI_CpuCopy8(void *source, unsigned int destination, unsigned int size);

/* Copies `size` bytes from source + sourceOffset into the map's cells at
 * byte `offset` (the cell buffer in main memory, not VRAM), with the
 * widest copy the size allows. A size that is a multiple of 32 is copied
 * twice: the first branch has no return. The later copies read
 * map->cells again instead of using `cells`, as the retail code does. */
void CopyTilemapCells(Tilemap *map, int offset, void *source, int sourceOffset,
                            unsigned int size) {
    int cells;

    if ((source != 0) && (size != 0)) {
        cells = (int) map->cells;
        if (cells != 0) {
            if (!(size & 0x1F)) {
                MIi_CpuCopyFast((unsigned int *)((int)source + sourceOffset), cells + offset, size);
            }
            if (!(size & 3)) {
                MIi_CpuCopy32((int *)((int)source + sourceOffset), (int *)((int)map->cells + offset), size);
                return;
            }
            if (!(size & 1)) {
                MIi_CpuCopy16((int)source + sourceOffset, (int *)((int)map->cells + offset), size);
                return;
            }
            MI_CpuCopy8((void *)((int)source + sourceOffset), (int)map->cells + offset, size);
        }
    }
}
