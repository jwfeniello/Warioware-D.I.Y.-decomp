/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearAllBgLayers main_02009b8c_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
#define FillTilemapCells target_02008e38
#define gBgLayers target_021a0ad0
/* NAMES END */
#include "wwdiy/scene.h"

void FillTilemapCells(void *, int, unsigned short, unsigned short);

#define BG_LAYERS 8                        /* the four BGs of both screens */

/* Clears the tilemaps of all backgrounds. The argument is not used. */
void ClearAllBgLayers(int *unused) {
    BgLayer *layer;
    int i;

    i = 0;
    do {
        layer = &gBgLayers[i];
        FillTilemapCells(layer, 0, 0, layer->size);
        i += 1;
    } while (i < BG_LAYERS);
}
