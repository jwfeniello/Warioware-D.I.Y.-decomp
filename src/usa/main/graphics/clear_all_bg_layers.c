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
