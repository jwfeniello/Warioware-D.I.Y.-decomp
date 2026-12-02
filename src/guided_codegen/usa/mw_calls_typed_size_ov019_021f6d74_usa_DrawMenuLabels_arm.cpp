#include "src/guided_codegen/usa/overlay19_label_canvas.h"
extern "C" LabelPosition target_0220c2f0[];

extern "C" void ov019_021f6d74_usa_DrawMenuLabels(void *scene, int count,
                                                  int firstId,
                                                  const u8 *enabled) {
  LabelMessage message;
  LabelSurface surface;
  CharCanvas chars;
  TextCanvas canvas;
  target_01ff81c4(&surface);
  target_0200c034(&message);
  target_01ff82f0(&surface, 28, 20);
  target_01ff8398(&surface, 0);
  target_0208b098(&chars, surface.pixels, 28, 20, 4);
  target_0203734c(&canvas, &chars, target_021a0a50, 0, 6);
  for (int i = 0; i < count; i++) {
    int color = enabled[i] ? 1 : 10;
    const char *text = target_0200c3cc(target_021a2760, firstId + i);
    target_0200bea0(&canvas, target_0220c2f0[i].x - 16,
                    target_0220c2f0[i].y - 37, color, text, target_0200ba60, 0);
  }
  target_01ff8724(&surface, 23, 32);
  target_0200c05c(&message);
  target_01ff81fc(&surface);
}
