#include "src/guided_codegen/usa/overlay19_label_canvas.h"
extern "C" {
extern u8 target_021cad24[];
void target_0200b9d8(unsigned short, TagCallbackInfo *);
int target_022063dc(u8 *);
int target_021f4abc(u8 *, int, u8 *, int, TextCanvas *, LabelSurface *, int,
                    int, int, const char *);
int target_021f3fd4(u8 *, int, u8 *, TextCanvas *, LabelSurface *, int, int,
                    int, const char *, const char *);
}
extern "C" void ov019_021f6a54_usa_DrawMenuRowMessages(u8 *scene) {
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
  for (int i = 0; i < 6; ++i) {
    u8 *data = *(u8 **)(target_021cad24 + 0xb2c) + 0xbb89;
    data += 720 * *(int *)(scene + 0x2b768);
    data += 120 * i;
    const char *text = target_0200c3cc(target_021a2760, 0x1401a5);
    int y = i * 20 + 3;
    if (i == 0) {
      if (!target_021f4abc(scene, 1, data + 48, i, &canvas, &surface, 122, y, 1,
                           text)) {
        int id = target_022063dc(scene) ? 0x1401a6 : 0x1401aa;
        const char *fallbackText = target_0200c3cc(target_021a2760, id);
        target_0200bea0(&canvas, 122, y, 2, fallbackText, target_0200b9d8, 0);
      }
    } else {
      if (!target_021f3fd4(scene, 1, data, &canvas, &surface, 122, y, 1, text,
                           text)) {
        int id = target_022063dc(scene) ? 0x1401a6 : 0x1401aa;
        const char *fallbackText = target_0200c3cc(target_021a2760, id);
        target_0200bea0(&canvas, 122, y, 2, fallbackText, target_0200b9d8, 0);
      }
    }
  }
  target_01ff8724(&surface, 23, 32);
  target_0200c05c(&message);
  target_01ff81fc(&surface);
}
