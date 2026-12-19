/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepCanvasSpinEffect main_02015528_usa_recovered_operand
#define FreeHeapLocked target_0200274c
#define DrawCanvasSpinEffectBand target_0201567c
#define FillCanvas target_01ff8398
#define MIi_CpuCopyFast target_020955c4
/* NAMES END */
#include "wwdiy/canvas.h"

/* Draws one frame of the effect (0x0201567c, not matched yet): probably
 * the pixels turned by `angle` and scaled by `scale` into buffers[3];
 * returns nonzero when the frame is complete. */
int DrawCanvasSpinEffectBand(CanvasBitmap *canvas, int angle, int scale);
void FillCanvas(CanvasBitmap *canvas, int color);
void FreeHeapLocked(void *block);
void MIi_CpuCopyFast(const void *source, void *destination, unsigned int size);

/* Step function of the canvas clear effect that InitCanvasEffectBuffers
 * sets up (graphics editor tool step 59, ApplyCanvasToolStep_ResizeBuffer);
 * returns 1 when done. Not a resize: each time 0x0201567c completes a
 * frame, the frame is copied from buffers[3] to the pixels and the angle
 * advances by angleStep, while the scale grows slowly up to 2 pi, faster
 * after it and faster again (by the width) after 4 pi. At 6 pi the canvas
 * is filled with fillColor and the buffers are freed. 4-bit canvases and
 * missing buffers end it at once. */
int StepCanvasSpinEffect(CanvasBitmap *canvas) {
    CanvasEffectState *effect = &canvas->tool.effect;
    int angle;

    if (canvas->surface.format == CANVAS_4BPP) {
        return 1;
    }
    if (canvas->buffers[2] == 0) {
        return 1;
    }
    if (canvas->buffers[3] == 0) {
        return 1;
    }
    if (canvas->buffers[0] == 0) {
        return 1;
    }
    if (DrawCanvasSpinEffectBand(canvas, effect->angle, effect->scale) != 0) {
        if (effect->angle >= CANVAS_EFFECT_SIX_PI) {
            FillCanvas(canvas, canvas->fillColor);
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
            return 1;
        }
        MIi_CpuCopyFast(canvas->buffers[3], canvas->surface.pixels, canvas->surface.size);
        effect->frame = effect->frame + 1;
        angle = effect->angle + effect->angleStep;
        effect->angle = angle;
        if (angle >= CANVAS_EFFECT_FOUR_PI) {
            effect->scale = effect->scaleStep * ((effect->width >> 6) + 1) + effect->scale;
        }
        if (effect->angle >= CANVAS_EFFECT_TWO_PI) {
            effect->scale = effect->scale + effect->scaleStep;
        } else {
            effect->scale = effect->scale + (effect->scaleStep >> 3);
        }
    }
    return 0;
}
