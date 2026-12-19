/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitCanvasEffectBuffers main_020152f8_usa_InitCanvasEffectBuffers
#define FreeHeapLocked target_0200274c
#define AllocWithFlags target_02002730
#define MIi_CpuCopyFast target_020955c4
#define LoadFile target_02001304
/* NAMES END */
#include "wwdiy/canvas.h"

extern "C" {
void FreeHeapLocked(void *);
void *AllocWithFlags(int size, int flags);
void MIi_CpuCopyFast(const void *source, void *destination, int size);
void *LoadFile(const void *file, int flags);
}

/* About the number of pixels in a band: rowsPerFrame is this divided by
 * the width, at least 1. */
#define EFFECT_BAND_PIXELS 2200
#define FX_ONE 4096
#define FX_PI 12867                  /* pi in 20.12 */

/* Sets up the canvas clear effect that ResizeCanvasBuffer (0x02015528)
 * then runs once a frame (graphics editor tool step 59,
 * ApplyCanvasToolStep_ResizeBuffer): frees the old effect buffers, keeps
 * the blank colour, measures the clip rectangle, picks the band of rows
 * just above the centre, angle step (bands + 1) * 2 degrees, scale 1 and
 * a scale step of (width << 12) / 16 / 180, then makes two copies of the pixels
 * (buffers[2], [3]) and loads `file` into buffers[0] (the editor passes
 * the effect table 0220550c). */
extern "C" void InitCanvasEffectBuffers(CanvasBitmap *canvas, int fillColor,
                                        const void *file) {
  CanvasEffectState *effect = &canvas->tool.effect;
  if (canvas->buffers[2]) {
    FreeHeapLocked(canvas->buffers[2]);
    canvas->buffers[2] = 0;
  }
  if (canvas->buffers[3]) {
    FreeHeapLocked(canvas->buffers[3]);
    canvas->buffers[3] = 0;
  }
  if (canvas->buffers[0]) {
    FreeHeapLocked(canvas->buffers[0]);
    canvas->buffers[0] = 0;
  }
  if (canvas->buffers[1]) {
    FreeHeapLocked(canvas->buffers[1]);
    canvas->buffers[1] = 0;
  }
  canvas->fillColor = fillColor;
  effect->centerX = (canvas->surface.clipLeft + canvas->surface.clipRight) / 2;
  effect->centerY = (canvas->surface.clipTop + canvas->surface.clipBottom) / 2;
  effect->width = canvas->surface.clipRight - canvas->surface.clipLeft;
  effect->height = canvas->surface.clipBottom - canvas->surface.clipTop;
  effect->rowBytes = (effect->width & 7) + ((effect->width >> 3) << 6);
  int rows = EFFECT_BAND_PIXELS / effect->width;
  effect->rowsPerFrame = rows > 1 ? rows : 1;
  if (effect->rowsPerFrame > effect->height)
    effect->rowsPerFrame = effect->height >> 1;
  effect->rowEnd = effect->centerY + 1;
  effect->rowStart = canvas->surface.clipTop >= effect->rowEnd - effect->rowsPerFrame
                         ? canvas->surface.clipTop
                         : effect->rowEnd - effect->rowsPerFrame;
  effect->frame = 1;
  effect->scaleStep = ((effect->width << 12) / 16) / 180;
  effect->scale = FX_ONE;
  effect->angleStep = (effect->height / effect->rowsPerFrame + 1) * FX_PI / 90;
  effect->angle = effect->angleStep;
  /* No case for other widths: the field keeps its old value. */
  switch (effect->width) {
  case 16:
    effect->widthShift = 4;
    break;
  case 32:
    effect->widthShift = 5;
    break;
  case 48:
    effect->widthShift = 6;
    break;
  case 64:
    effect->widthShift = 6;
    break;
  case 192:
    effect->widthShift = 8;
    break;
  }
  canvas->buffers[2] = AllocWithFlags(canvas->surface.size, 0);
  MIi_CpuCopyFast(canvas->surface.pixels, canvas->buffers[2], canvas->surface.size);
  canvas->buffers[3] = AllocWithFlags(canvas->surface.size, 0);
  MIi_CpuCopyFast(canvas->surface.pixels, canvas->buffers[3], canvas->surface.size);
  canvas->buffers[0] = LoadFile(file, 0);
}
