#include "wwdiy/menu_ui.h"
#include "wwdiy/decls/main_lib_nitro.h"


#define MASK_ROW_BYTES (MASK_ROWS * 2)

/* Empties the mask's rows drawn this frame. */
void ClearMaskRows(MenuMask *mask) {
    MIi_CpuClearFast(0, (void *)((mask->buffer * MASK_ROW_BYTES) + (int)mask->rows), MASK_ROW_BYTES);
}
