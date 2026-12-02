#include "src/guided_codegen/usa/text_direction.h"
struct TagCallbackInfo {
  TextCanvas canvas;
  const char *next;
  int x, y, color;
  void *context;
};
extern "C" {
void target_0208b098(CharCanvas *, u8 *, int, int, int),
    target_01ff87cc(u8 *, int, int);
extern u8 target_021a0a38[];
void target_0200b7d4(unsigned short, TagCallbackInfo *);
int target_020011ec(const char *),
    target_0200b678(void *, int, const char *, int);
void target_0208b9cc(TextCanvas *, int, int, int, const char *, TagCallback,
                     void *, Direction);
}

extern "C" void ov016_021e3bec_usa_DrawWrappedMessage(u8 *scene,
                                                      const char *text) {
  CharCanvas chars;
  TextCanvas canvas;
  TagCallbackInfo tag;
  char glyph[256];
  target_0208b098(&chars, *(u8 **)(scene + 0x2514), 24, 3, 4);
  canvas.characters = &chars;
  canvas.font = target_021a0a38;
  canvas.horizontalSpacing = 4;
  canvas.verticalSpacing = 16;
  chars.methods->clear(&chars, 1);
  if (text && *text) {
    int x = 1, y = 0;
    while (*text) {
      char *out = glyph;
      while (*text) {
        if (*text == 26) {
          tag.next = text + 1;
          target_0200b7d4(*text, &tag);
          text = tag.next;
          continue;
        }
        int length = target_020011ec(text);
        for (int i = 0; i < length; i++)
          *out++ = *text++;
        break;
      }
      *out = 0;
      if ((u8)*glyph == 10 || x + 10 > 192) {
        y += 13;
        x = 1;
      }
      Direction dir;
      void *font = canvas.font;
      target_020b68d0(&dir, sizeof(dir));
      switch (static_cast<const CanvasFont *>(font)->info->glyph->flags) {
      case 0:
      case 7:
        dir.x = 1;
        break;
      case 1:
      case 2:
        dir.y = 1;
        break;
      case 3:
      case 4:
        dir.x = -1;
        break;
      case 5:
      case 6:
        dir.y = -1;
        break;
      }

      target_0208b9cc(&canvas, x, y, 2, glyph, target_0200b7d4, 0, dir);
      x += target_0200b678(target_021a0a38, 2, glyph, 0);
    }
  }
  target_01ff87cc(scene + 0x2510, 23, 0x6b00);
}
