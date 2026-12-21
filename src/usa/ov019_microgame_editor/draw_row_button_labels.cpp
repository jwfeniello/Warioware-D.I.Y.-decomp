#include "generated/overlay19_label_canvas.h"
#include "wwdiy/microgame_editor.h"
extern "C" EditorButtonLayout gRowButtonLayout[];  /* layout of rowButtons */

/* Main-screen BG 3 (wwdiy/canvas.h flags), at tile byte 32. */
#define LABELS_VRAM (GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 3)
#define COLOR_NORMAL 1
#define COLOR_DIM 10   /* probably grey */

/* Draws the labels of the first `count` row buttons into a cleared
 * 28 x 20 tile canvas: message firstId + i centred at the button's layout
 * position moved by (-16, -37), in color 1 where flags[i] is set and 10
 * otherwise (RefreshEditorActionFocus passes bit 7 of the flags of four
 * controls). Copies the
 * canvas to main-screen BG 3. */
extern "C" void DrawRowButtonLabels(MicrogameEditor *editor, int count,
                                       int firstId, const u8 *flags) {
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
  for (int i = 0; i < count; i++) {
    int color = flags[i] ? COLOR_NORMAL : COLOR_DIM;
    const char *text = GetMessageString(gMessageBank, firstId + i);
    DrawCenteredTaggedText(&canvas, gRowButtonLayout[i].x - 16,
                    gRowButtonLayout[i].y - 37, color, text, SkipTextTagCallback, 0);
  }
  CopyCanvasToVram(&surface, LABELS_VRAM, 32);
  FreeTextStringBuffer(&message);
  DestructImageBuffer(&surface);
}
