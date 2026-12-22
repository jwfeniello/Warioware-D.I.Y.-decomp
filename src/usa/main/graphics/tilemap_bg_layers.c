#include "wwdiy/widget.h"
#include "wwdiy/decls/main_lib_c_runtime.h"

void FillTilemapCells();
void *DestructTilemap();
void ConstructTilemap();

#define BG_LAYERS 8

/* Sets all cells of a tilemap to `cell`. */
void FillTilemapRange(Tilemap *map, unsigned short cell) {
    FillTilemapCells(map, 0, cell, map->size);
}

/* Constructs the array of background tilemaps (gBgLayers). */
Tilemap *ConstructBgLayers(Tilemap *layers) {
    __cxa_vec_ctor(layers, BG_LAYERS, sizeof(Tilemap), ConstructTilemap, DestructTilemap);
    return layers;
}
