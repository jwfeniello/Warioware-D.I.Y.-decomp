/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QueueTileLayerUpload main_020168f8_usa_m2c_stackargs_sweep_sp2p4_natural_s
#define UploadSpriteTilesToVram target_020087c8
#define GetTileLayerVramOffset target_02016d7c
#define GetTileLayerMainVramOffset target_02016e48
#define GetTileLayerSubVramOffset target_02016ef8
/* NAMES END */
#include "wwdiy/canvas.h"

int GetTileLayerVramOffset(const void *);
int GetTileLayerMainVramOffset(const void *);
int GetTileLayerSubVramOffset(const void *);
void UploadSpriteTilesToVram(int, int, int, int, unsigned int *);

/* Queues the pixels of the canvas a tile layer shows for the VRAM of its
 * target: of both screens when both engine bits are set. UploadTileLayer does the same at once. */
void QueueTileLayerUpload(CanvasTileLayer *layer) {
    unsigned int *unused;                  /* the last argument, always null */
    int subOffset;
    int offset;
    int mainOffset;
    const CanvasSurface *surface;
    const CanvasSurface *mainSurface;
    const CanvasSurface *subSurface;
    const CanvasSurface *onlySurface;

    surface = layer->surface;
    if ((surface != 0) && (surface->pixels != 0)) {
        if ((layer->target & CANVAS_TARGET_ENGINES) == CANVAS_TARGET_ENGINES) {
            mainOffset = GetTileLayerMainVramOffset(layer);
            subOffset = GetTileLayerSubVramOffset(layer);
            mainSurface = layer->surface;
            unused = 0;
            UploadSpriteTilesToVram((layer->target & ~CANVAS_TARGET_ENGINES) | GRAPHICS_MAIN_ENGINE,
                                    (int)mainSurface->pixels, mainOffset, mainSurface->size, unused);
            subSurface = layer->surface;
            unused = 0;
            UploadSpriteTilesToVram((layer->target & ~CANVAS_TARGET_ENGINES) | GRAPHICS_SUB_ENGINE,
                                    (int)subSurface->pixels, subOffset, subSurface->size, unused);
            return;
        }
        offset = GetTileLayerVramOffset(layer);
        onlySurface = layer->surface;
        unused = 0;
        UploadSpriteTilesToVram(layer->target, (int)onlySurface->pixels, offset, onlySurface->size, unused);
    }
}
