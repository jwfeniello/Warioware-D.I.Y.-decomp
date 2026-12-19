/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearMaskRows main_0204645c_usa_m2c_consensus_sweep_sp2p4_byte
#define MIi_CpuClearFast target_02095568
/* NAMES END */
#include "wwdiy/menu_ui.h"

void MIi_CpuClearFast(int value, void *, unsigned int size);

#define MASK_ROW_BYTES (MASK_ROWS * 2)

/* Empties the mask's rows drawn this frame. */
void ClearMaskRows(MenuMask *mask) {
    MIi_CpuClearFast(0, (void *)((mask->buffer * MASK_ROW_BYTES) + (int)mask->rows), MASK_ROW_BYTES);
}
