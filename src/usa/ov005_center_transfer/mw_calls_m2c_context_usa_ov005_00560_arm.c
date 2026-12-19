/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyScreenToLayer ov005_021fa554_usa_context
#define CopyTilemapCells target_02008f1c
#define MI_CpuFill8 target_0209561c
#define gBgLayers target_021a0ad0
/* NAMES END */
#include "wwdiy/center_exchange.h"
typedef unsigned short u16;

 CopyTilemapCells();
 MI_CpuFill8();

/* Copies a whole screen into BG layer `layer` (an index of gBgLayers) and
 * clears what is left of the layer if the screen is smaller. */
void CopyScreenToLayer(CenterScene *scene, void *layer, BgLayer *screen) {
    BgLayer *target;
    u16 screenSize;
    u16 targetSize;

    target = (BgLayer *) ((int) layer * sizeof(BgLayer) + (int) gBgLayers);
    CopyTilemapCells((void *) target, 0, screen->cells, 0, (unsigned int) screen->size);
    targetSize = target->size;
    screenSize = screen->size;
    if ((unsigned int) targetSize <= (unsigned int) screenSize) {
        return;
    }
    MI_CpuFill8((int) target->cells + screenSize, 0, targetSize - screenSize);
}
