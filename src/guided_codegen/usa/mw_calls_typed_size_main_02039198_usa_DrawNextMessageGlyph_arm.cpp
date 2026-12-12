/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawNextMessageGlyph main_02039198_usa_DrawNextMessageGlyph
#define MeasureMessageGlyph target_0200b7d4
#define gFont target_021a0a38
#define NNSi_G2dGetTextDirection target_02037360
#define GetUtf8SequenceLength target_020011ec
#define QueueCanvasToVram target_01ff87cc
#define NNSi_G2dTextCanvasDrawTaggedText target_0208b9cc
#define MeasureTextLine target_0200b678
/* NAMES END */
#include "src/guided_codegen/usa/text_direction.h"
extern "C" {
extern u8 gFont[];
Direction NNSi_G2dGetTextDirection(void *);
int GetUtf8SequenceLength(const char *);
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
extern "C" void MeasureMessageGlyph(unsigned short, TagState *),
    QueueCanvasToVram(u8 *, int, int);
extern "C" void NNSi_G2dTextCanvasDrawTaggedText(TextCanvas *, int, int, int, const char *,
                                void (*)(unsigned short, TagState *), void *,
                                Direction);
extern "C" int MeasureTextLine(void *, int, const char *, int);

extern "C" void DrawNextMessageGlyph(MessageScene *scene) {
  if (!scene->cursor || !*scene->cursor)
    return;
  TagState tag;
  char glyph[256];
  char *out = glyph;
  while (*scene->cursor) {
    if (*scene->cursor == 26) {
      tag.next = scene->cursor + 1;
      MeasureMessageGlyph(*scene->cursor, &tag);
      scene->cursor = tag.next;
      scene->color = tag.color;
      continue;
    }
    int length = GetUtf8SequenceLength(scene->cursor);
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
  NNSi_G2dTextCanvasDrawTaggedText(&scene->canvas, x, y, color, glyph, MeasureMessageGlyph, 0,
                  NNSi_G2dGetTextDirection(scene->canvas.font));
  scene->x += MeasureTextLine(gFont, 2, glyph, 0);
  QueueCanvasToVram(scene->surface, 38, 512);
}
