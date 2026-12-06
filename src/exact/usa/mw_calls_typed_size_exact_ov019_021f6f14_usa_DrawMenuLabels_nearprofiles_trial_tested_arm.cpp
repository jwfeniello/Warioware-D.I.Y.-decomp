#include "src/guided_codegen/usa/overlay19_label_canvas.h"
extern "C" const LabelPosition target_0220ce70[];

extern "C" void ov019_021f6f14_usa_DrawMenuLabels_v0() {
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
  { int color = 10; const char *text = target_0200c3cc(target_021a2760, 0x1400a3 + 0); target_0200bea0(&canvas, target_0220ce70[0].x - 16, target_0220ce70[0].y - 37, color, text, target_0200ba60, 0); }
  { int color = 10; const char *text = target_0200c3cc(target_021a2760, 0x1400a3 + 1); target_0200bea0(&canvas, target_0220ce70[1].x - 16, target_0220ce70[1].y - 37, color, text, target_0200ba60, 0); }
  { int color = 10; const char *text = target_0200c3cc(target_021a2760, 0x1400a3 + 2); target_0200bea0(&canvas, target_0220ce70[2].x - 16, target_0220ce70[2].y - 37, color, text, target_0200ba60, 0); }
  target_01ff8724(&surface, 23, 32);
  target_0200c05c(&message);
  target_01ff81fc(&surface);
}
