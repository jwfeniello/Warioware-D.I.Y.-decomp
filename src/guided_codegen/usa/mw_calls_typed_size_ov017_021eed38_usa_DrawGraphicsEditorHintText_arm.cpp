#include "src/guided_codegen/usa/member_callback.h"
#include "src/guided_codegen/usa/text_direction.h"
extern "C" {
extern MemberCallbackRecord target_02202600[];
void target_020ab428(char *, const char *),
    target_0208b098(CharCanvas *, u8 *, int, int, int),
    target_0208b7c8(TextCanvas *, int, int, int, int, const char *, Direction);
int target_020011ec(const char *), target_0208a1cc(void *, int, const char *);
u8 *target_02091228();
}
struct TextPanel {
  u8 padding[20];
  short width;
};

extern "C" void ov017_021eed38_usa_DrawGraphicsEditorHintText(u8 *s, u8 *b) {
  if (*(char **)(s + 0x1de40)) {
    TextPanel *panel = (TextPanel *)(s + 0x13de4);
    do {
      char text[256];
      target_020ab428(text, *(char **)(s + 0x1de40));
      int length = target_020011ec(text);
      text[length] = 0;
      *(char **)(s + 0x1de40) += length;
      CharCanvas characters;
      target_0208b098(&characters, target_02091228() + 0x6000, 22, 2, 4);
      TextCanvas canvas;
      canvas.characters = &characters;
      canvas.font = s + 0x250c;
      canvas.horizontalSpacing = 1;
      canvas.verticalSpacing = 1;
      int pos = *(int *)(s + 0x1de44);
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

      target_0208b7c8(&canvas, pos, 0, 1, 9, text, dir);
      *(int *)(s + 0x1de44) +=
          target_0208a1cc(canvas.font, canvas.horizontalSpacing, text);
      b[188]++;
      if (*(int *)(s + 0x1de44) >= panel->width)
        return;
      if (!text[0]) {
        *(int *)(s + 0x13c5c) = 0;
        MemberCallbackRecord cb = target_02202600[115];
        cb.encodedThisAdjustment -= 112;
        *(MemberCallbackRecord *)(s + 0x13cac) = cb;
        return;
      }
    } while (true);
  }
}
