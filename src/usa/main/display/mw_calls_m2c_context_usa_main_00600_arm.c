/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawDashedCanvasRectangle main_02013820_usa_context
#define StepCanvasScatterEffect main_02015e9c_usa_context
#define UpdateBurstParticleTool main_020163fc_usa_context
#define FreeHeapLocked target_0200274c
#define DrawDashedCanvasLine target_0201351c
#define FillCanvas target_01ff8398
#define DrawCanvasScatterBand target_02015f54
#define UpdateBurstParticles target_020164bc
/* NAMES END */
#include "wwdiy/canvas.h"

void FillCanvas();
void FreeHeapLocked();
void DrawDashedCanvasLine();
int DrawCanvasScatterBand();
int UpdateBurstParticles();

/* Draws the outline of a rectangle in two alternating colours. `phase` is the
 * dash counter, which runs on from one side to the next. */
void DrawDashedCanvasRectangle(int canvas, int left, int top, int right, int bottom, int colorA, int colorB, int phase) {
    DrawDashedCanvasLine(canvas, left, top, right, top, colorA, colorB, phase);
    DrawDashedCanvasLine(canvas, right, top, right, bottom, colorA, colorB, phase);
    DrawDashedCanvasLine(canvas, right, bottom, left, bottom, colorA, colorB, phase);
    DrawDashedCanvasLine(canvas, left, bottom, left, top, colorA, colorB, phase);
}

/* One frame of the scatter clear effect (InitCanvasDisplacementField): draws
 * the picture's pixels further out. At the end fills the canvas with the
 * blank colour, frees the buffers and returns 1; also 1 when the canvas is
 * not 8-bit or has no buffers. */
int StepCanvasScatterEffect(CanvasBitmap *canvas) {
    void *copy;
    void *work;
    void *offsets;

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
    if (DrawCanvasScatterBand(canvas) != 0) {
        FillCanvas(canvas, canvas->fillColor);
        copy = canvas->buffers[2];
        if (copy != 0) {
            FreeHeapLocked(copy);
            canvas->buffers[2] = 0;
        }
        work = canvas->buffers[3];
        if (work != 0) {
            FreeHeapLocked(work);
            canvas->buffers[3] = 0;
        }
        offsets = canvas->buffers[0];
        if (offsets != 0) {
            FreeHeapLocked(offsets);
            canvas->buffers[0] = 0;
        }
        return 1;
    }
    return 0;
}

/* The same for the burst clear effect (InitCanvasBurstEffect), which uses
 * the particle tables in buffers 0 and 1. */
int UpdateBurstParticleTool(CanvasBitmap *canvas) {
    void *buffer2;
    void *buffer3;
    void *buffer0;
    void *buffer1;

    if (canvas->surface.format == CANVAS_4BPP) {
        return 1;
    }
    if (canvas->buffers[0] == 0) {
        return 1;
    }
    if (canvas->buffers[1] == 0) {
        return 1;
    }
    if (UpdateBurstParticles(canvas) != 0) {
        FillCanvas(canvas, canvas->fillColor);
        buffer2 = canvas->buffers[2];
        if (buffer2 != 0) {
            FreeHeapLocked(buffer2);
            canvas->buffers[2] = 0;
        }
        buffer3 = canvas->buffers[3];
        if (buffer3 != 0) {
            FreeHeapLocked(buffer3);
            canvas->buffers[3] = 0;
        }
        buffer0 = canvas->buffers[0];
        if (buffer0 != 0) {
            FreeHeapLocked(buffer0);
            canvas->buffers[0] = 0;
        }
        buffer1 = canvas->buffers[1];
        if (buffer1 != 0) {
            FreeHeapLocked(buffer1);
            canvas->buffers[1] = 0;
        }
        return 1;
    }
    return 0;
}
