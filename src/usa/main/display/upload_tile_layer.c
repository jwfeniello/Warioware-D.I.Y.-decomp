#include "wwdiy/canvas.h"

/* Unprototyped: GetTileLayerVramOffset is passed two extra arguments, as in
 * the retail code (they are not used). */
extern int GetTileLayerVramOffset();
extern int GetTileLayerMainVramOffset(const CanvasTileLayer *layer);
extern int GetTileLayerSubVramOffset(const CanvasTileLayer *layer);
extern void CopyToVram(unsigned int target, const void *source, int offset,
                                   unsigned int size);

/* Copies a tile layer's surface to its tiles in VRAM (CopyToVram
 * to the byte offset of `tile`). A layer on both engines is copied to each,
 * with the offset computed for that engine. Does nothing without a
 * surface or before the surface has pixels. The second and third
 * arguments are not used. */
void UploadTileLayer(const CanvasTileLayer *layer, int unused1, int unused2) {
    const CanvasSurface *surface;
    int offset;
    int subOffset;

    surface = layer->surface;
    if (surface != 0 && surface->pixels != 0) {
        if ((layer->target & CANVAS_TARGET_ENGINES) == CANVAS_TARGET_ENGINES) {
            offset = GetTileLayerMainVramOffset(layer);
            subOffset = GetTileLayerSubVramOffset(layer);
            CopyToVram((layer->target & ~CANVAS_TARGET_ENGINES) | GRAPHICS_MAIN_ENGINE,
                                   layer->surface->pixels, offset, layer->surface->size);
            CopyToVram((layer->target & ~CANVAS_TARGET_ENGINES) | GRAPHICS_SUB_ENGINE,
                                   layer->surface->pixels, subOffset, layer->surface->size);
            return;
        }
        offset = GetTileLayerVramOffset(layer, layer->target & CANVAS_TARGET_ENGINES, unused2);
        CopyToVram(layer->target, layer->surface->pixels, offset, layer->surface->size);
    }
}
