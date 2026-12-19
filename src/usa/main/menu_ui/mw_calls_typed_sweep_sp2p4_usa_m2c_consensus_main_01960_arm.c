/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearMaskRows main_0204645c_usa_m2c_consensus_sweep_sp2p4_byte
#define MemFill32 target_02095568
/* NAMES END */
#include "wwdiy/menu_ui.h"

void MemFill32(int value, void *, unsigned int size);

#define MASK_ROW_BYTES (MASK_ROWS * 2)

/* Empties the mask's rows drawn this frame. */
void ClearMaskRows(MenuMask *mask) {
    MemFill32(0, (void *)((mask->buffer * MASK_ROW_BYTES) + (int)mask->rows), MASK_ROW_BYTES);
}
