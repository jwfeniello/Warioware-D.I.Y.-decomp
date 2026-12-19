/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FillTilemapRange main_02008e20_usa_m2c
#define ConstructBgLayers main_02009ae8_usa_m2c
#define FillTilemapCells target_02008e38
#define ConstructArrayElements target_020b5f70
#define DestructTilemap target_02008c44
#define ConstructTilemap target_02008c18
/* NAMES END */
#include "wwdiy/widget.h"

void FillTilemapCells();
void ConstructArrayElements();
void *DestructTilemap();
void ConstructTilemap();

#define BG_LAYERS 8

/* Sets all cells of a tilemap to `cell`. */
void FillTilemapRange(Tilemap *map, unsigned short cell) {
    FillTilemapCells(map, 0, cell, map->size);
}

/* Constructs the array of background tilemaps (gBgLayers). */
Tilemap *ConstructBgLayers(Tilemap *layers) {
    ConstructArrayElements(layers, BG_LAYERS, sizeof(Tilemap), ConstructTilemap, DestructTilemap);
    return layers;
}
