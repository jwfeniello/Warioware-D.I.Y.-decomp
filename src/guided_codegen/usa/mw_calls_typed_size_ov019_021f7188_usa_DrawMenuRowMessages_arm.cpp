#include "src/guided_codegen/usa/overlay19_label_canvas.h"
extern "C" {
extern u8 target_021cad24[];
void target_0200b9d8(unsigned short, TagCallbackInfo *);
int target_02206698(u8 *);
int target_021f668c(u8 *, int, u8 *, TextCanvas *, int, int, int, const char *,
                    const char *);
}
extern "C" void ov019_021f7188_usa_DrawMenuRowMessages(u8 *scene) {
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

    const char *text = target_0200c3cc(target_021a2760, 0x1401a5);
    int y = i * 20 + 3;
    if (!target_021f668c(scene, 1, data + 0x2a30 + 6 * i, &canvas, 140, y, 1,
                         text, text)) {
      int id = target_02206698(scene) ? 0x1401a6 : 0x1401aa;
      const char *fallbackText = target_0200c3cc(target_021a2760, id);
      target_0200bea0(&canvas, 140, y, 2, fallbackText, target_0200b9d8, 0);
    }
  }
  target_01ff8724(&surface, 23, 32);
  target_0200c05c(&message);
  target_01ff81fc(&surface);
}
