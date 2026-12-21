#include "generated/overlay19_label_canvas.h"
#include "wwdiy/microgame_editor.h"
extern "C" EditorButtonLayout gSpeedButtonLayout[];  /* layout of speedButtons */

/* Main-screen BG 3 (wwdiy/canvas.h flags), at tile byte 32. */
#define LABELS_VRAM (GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 3)
#define COLOR_DIM 10   /* probably grey */

/* Draws the labels of the first five speed buttons (messages
 * 0x1400cd-0x1400d1, color 10) into a cleared 28 x 20 tile canvas, centred
 * at each button's layout position moved by (-16, -37), and copies it to
 * main-screen BG 3. */
extern "C" void DrawSpeedButtonLabels() {
  LabelMessage message;
  LabelSurface surface;
  CharCanvas chars;
  TextCanvas canvas;
  ConstructImageBuffer(&surface);
  InitTextStringBuffer(&message);
  InitCanvasSurface(&surface, 28, 20);
  FillCanvas(&surface, 0);
  NNS_G2dCharCanvasInitForBG(&chars, surface.pixels, 28, 20, 4);
  NNS_G2dTextCanvasInit(&canvas, &chars, target_021a0a50, 0, 6);
  for (int i = 0; i < 5; i++) {
    int color = COLOR_DIM;
    const char *text = GetMessageString(gMessageBank, 0x1400cd + i);
    DrawCenteredTaggedText(&canvas, gSpeedButtonLayout[i].x - 16,
                    gSpeedButtonLayout[i].y - 37, color, text, SkipTextTagCallback, 0);
  }
  CopyCanvasToVram(&surface, LABELS_VRAM, 32);
  FreeTextStringBuffer(&message);
  DestructImageBuffer(&surface);
}
