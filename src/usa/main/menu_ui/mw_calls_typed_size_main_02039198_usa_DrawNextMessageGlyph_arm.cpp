/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawNextMessageGlyph main_02039198_usa_DrawNextMessageGlyph
#define HandleHelpTextColorTag target_0200b7d4
#define gFont target_021a0a38
#define NNSi_G2dGetTextDirection target_02037360
#define GetUtf8SequenceLength target_020011ec
#define QueueCanvasToVram target_01ff87cc
#define NNSi_G2dTextCanvasDrawTaggedText target_0208b9cc
#define MeasureTextLine target_0200b678
/* NAMES END */
#include "generated/text_direction.h"
#include "wwdiy/menu_ui.h"
extern "C" {
extern u8 gFont[];
Direction NNSi_G2dGetTextDirection(void *);
int GetUtf8SequenceLength(const char *);
}
/* NitroSystem's tag callback information (NNSG2dTagCallbackInfo): the
 * callback reads a tag from `next` and moves it past the tag. */
struct TagState {
  TextCanvas canvas;
  const char *next;
  int x, y, color;
  void *param;
};
/* The part of the scene base (SceneBase in wwdiy/scene.h) that types the
 * message bar's text one character at a time. scene.h has the words at
 * 0x23C8 and 0x23DC-0x23E4 as barMessage and barPenX, barPenY, barColor; here they
 * are the text still to draw, the pen position and the colour. */
struct MessageScene {
  u8 head[0x233c];
  CanvasSurface image;            /* 0x233C SceneBase.barImages[0] */
  u8 pad2364[0x23b8 - 0x2364];
  TextCanvas canvas;              /* 0x23B8 SceneBase.barTextCanvas */
  const char *cursor;             /* 0x23C8 the next character to draw; null for none */
  u8 pad23CC[16];
  int x, y;                       /* 0x23DC the pen position in pixels */
  u8 color;                       /* 0x23E4 set by colour tags */
};
extern "C" void HandleHelpTextColorTag(unsigned short, TagState *),
    QueueCanvasToVram(CanvasSurface *, int, int);
extern "C" void NNSi_G2dTextCanvasDrawTaggedText(TextCanvas *, int, int, int, const char *,
                                void (*)(unsigned short, TagState *), void *,
                                Direction);
extern "C" int MeasureTextLine(void *, int, const char *, int);

#define MESSAGE_TAG_START 0x1A         /* starts a tag (NNS text tags) */
#define MESSAGE_LINE_HEIGHT 11
#define MESSAGE_LEFT 2
/* VRAM target of barImages[0]: sub engine, BG, BG2 (canvas.h). */
#define BAR_TARGET (GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 2)
#define BAR_VRAM 0x200

/* Draws the next character of the bar's message: tags before it are run
 * through HandleHelpTextColorTag (they can change the colour), a newline moves
 * the pen to the start of the next line, the character is drawn at the pen,
 * the pen moves right by its width, and the image is queued for sub BG2. */
extern "C" void DrawNextMessageGlyph(MessageScene *scene) {
  if (!scene->cursor || !*scene->cursor)
    return;
  TagState tag;
  char glyph[256];
  char *out = glyph;
  while (*scene->cursor) {
    if (*scene->cursor == MESSAGE_TAG_START) {
      tag.next = scene->cursor + 1;
      HandleHelpTextColorTag(*scene->cursor, &tag);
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
  if ((u8)glyph[0] == '\n') {
    scene->x = MESSAGE_LEFT;
    scene->y += MESSAGE_LINE_HEIGHT;
  }
  int y = scene->y;
  int color = scene->color;
  /* Read through a volatile pointer: a plain read is scheduled earlier. */
  int x = ((const volatile MessageScene *)scene)->x;
  NNSi_G2dTextCanvasDrawTaggedText(&scene->canvas, x, y, color, glyph, HandleHelpTextColorTag, 0,
                  NNSi_G2dGetTextDirection(scene->canvas.font));
  scene->x += MeasureTextLine(gFont, 2, glyph, 0);
  QueueCanvasToVram(&scene->image, BAR_TARGET, BAR_VRAM);
}
