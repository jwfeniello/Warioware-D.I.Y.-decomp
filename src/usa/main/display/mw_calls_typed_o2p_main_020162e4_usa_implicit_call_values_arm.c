/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitCanvasBurstEffect main_020162e4_usa_implicit_call_values
#define FreeHeapLocked target_0200274c
#define MIi_CpuClearFast target_02095568
#define AllocWithFlags target_02002730
/* NAMES END */
#include "wwdiy/canvas.h"

void FreeHeapLocked(void *block);
void MIi_CpuClearFast(unsigned int value, void *destination, int size);
void *AllocWithFlags(int size, int flags);

/* Entries of the two tables per 16 pixels of width (at least one group). */
#define BURST_ENTRIES_PER_16_PIXELS 8

/* Sets up the canvas clear effect that UpdateBurstParticleTool
 * (0x020163fc, graphics editor step ApplyCanvasToolStep_BurstParticle)
 * runs: frees the old effect buffers, keeps the blank colour, measures the
 * clip rectangle, clears three counters (0x3C, 0x50, 0x58; their use in
 * this effect is not known) and allocates two zeroed tables of
 * max(width / 16, 1) * 8 words in buffers[0] and [1], probably one entry
 * per particle; the count is stored in rowBytes. */
void InitCanvasBurstEffect(CanvasBitmap *canvas, int fillColor) {
    CanvasEffectState *effect = &canvas->tool.effect;
    int groups;
    int count;

    if (canvas->buffers[2] != 0) {
        FreeHeapLocked(canvas->buffers[2]);
        canvas->buffers[2] = 0;
    }
    if (canvas->buffers[3] != 0) {
        FreeHeapLocked(canvas->buffers[3]);
        canvas->buffers[3] = 0;
    }
    if (canvas->buffers[0] != 0) {
        FreeHeapLocked(canvas->buffers[0]);
        canvas->buffers[0] = 0;
    }
    if (canvas->buffers[1] != 0) {
        FreeHeapLocked(canvas->buffers[1]);
        canvas->buffers[1] = 0;
    }
    canvas->fillColor = fillColor;
    effect->width = canvas->surface.clipRight - canvas->surface.clipLeft;
    groups = 1;
    effect->height = canvas->surface.clipBottom - canvas->surface.clipTop;
    effect->widthShift = 0;
    effect->centerX = 0;
    effect->scale = 0;
    effect->frame = 1;
    if (effect->width / 16 > 1) {
        groups = effect->width / 16;
    }
    count = groups * BURST_ENTRIES_PER_16_PIXELS;
    effect->rowBytes = count;
    canvas->buffers[0] = AllocWithFlags(count * 4, 0);
    canvas->buffers[1] = AllocWithFlags(effect->rowBytes * 4, 0);
    MIi_CpuClearFast(0, canvas->buffers[0], effect->rowBytes * 4);
    MIi_CpuClearFast(0, canvas->buffers[1], effect->rowBytes * 4);
}
