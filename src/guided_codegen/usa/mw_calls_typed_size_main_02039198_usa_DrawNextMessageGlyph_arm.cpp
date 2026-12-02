#include "src/guided_codegen/usa/text_direction.h"
extern "C" {
extern u8 target_021a0a38[];
Direction target_02037360(void *);
int target_020011ec(const char *);
}
struct TagState {
  TextCanvas canvas;
  const char *next;
  int x, y, color;
  void *param;
};
struct MessageScene {
  u8 prefix[0x233c];
  u8 surface[0x7c];
  TextCanvas canvas;
  const char *cursor;
  u8 gap[16];
  int x, y;
  u8 color;
};
extern "C" void target_0200b7d4(unsigned short, TagState *),
    target_01ff87cc(u8 *, int, int);
extern "C" void target_0208b9cc(TextCanvas *, int, int, int, const char *,
                                void (*)(unsigned short, TagState *), void *,
                                Direction);
extern "C" int target_0200b678(void *, int, const char *, int);

extern "C" void main_02039198_usa_DrawNextMessageGlyph(MessageScene *scene) {
  if (!scene->cursor || !*scene->cursor)
    return;
  TagState tag;
  char glyph[256];
  char *out = glyph;
  while (*scene->cursor) {
    if (*scene->cursor == 26) {
      tag.next = scene->cursor + 1;
      target_0200b7d4(*scene->cursor, &tag);
      scene->cursor = tag.next;
      scene->color = tag.color;
      continue;
    }
    int length = target_020011ec(scene->cursor);
    for (int i = 0; i < length; ++i)
      *out++ = *scene->cursor++;
    break;
  }
  *out = 0;
  if ((u8)glyph[0] == 10) {
    scene->x = 2;
    scene->y += 11;
  }
  int y = scene->y;
  int color = scene->color;
  int x = ((const volatile MessageScene *)scene)->x;
  target_0208b9cc(&scene->canvas, x, y, color, glyph, target_0200b7d4, 0,
                  target_02037360(scene->canvas.font));
  scene->x += target_0200b678(target_021a0a38, 2, glyph, 0);
  target_01ff87cc(scene->surface, 38, 512);
}
