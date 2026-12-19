/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetBackgroundLayers main_02009b20_usa_call
#define ReleaseBackgroundLayers main_02009b64_usa_call
#define SkipTextTagCallback main_0200ba60_usa_call
#define AllocateTilemapCells target_02008d08
#define ReleaseTilemapCells target_02008dec
/* NAMES END */
#include "wwdiy/widget.h"

#define BG_LAYERS 8                        /* BG0-BG3 of both engines */

void AllocateTilemapCells(Tilemap *map, unsigned int screenSize);
void ReleaseTilemapCells(Tilemap *map);

/* Gives all eight BG layers (gBgLayers) an empty 32 x 32 text tilemap that
 * is not copied to the screen yet. */
void ResetBackgroundLayers(Tilemap *layers) {
    int i;

    for (i = 0; i < BG_LAYERS; ++i) {
        Tilemap *layer = &layers[i];
        layer->format = TILEMAP_TEXT;
        AllocateTilemapCells(layer, TILEMAP_SIZE_32x32);
        layer->visible = 0;
    }
}

/* Frees the cells of all eight BG layers. */
void ReleaseBackgroundLayers(Tilemap *layers) {
    int i;

    for (i = 0; i < BG_LAYERS; ++i) {
        ReleaseTilemapCells(&layers[i]);
    }
}

/* A tag callback that draws nothing: moves the text past a tag and leaves
 * the colour and the pen alone. The editor's labels are drawn with it. */
void SkipTextTagCallback(int tag, TextTagInfo *info) {
    if (tag == TEXT_TAG) {
        info->text = info->text + info->text[0] - 1;
    }
}
