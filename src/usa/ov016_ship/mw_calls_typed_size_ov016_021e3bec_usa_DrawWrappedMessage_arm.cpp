/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawWrappedMessage ov016_021e3bec_usa_DrawWrappedMessage
#define HandleHelpTextColorTag target_0200b7d4
#define gFont target_021a0a38
#define NNS_G2dCharCanvasInitForBG target_0208b098
#define QueueCanvasToVram target_01ff87cc
#define GetUtf8SequenceLength target_020011ec
#define MeasureTextLine target_0200b678
#define NNSi_G2dTextCanvasDrawTaggedText target_0208b9cc
#define MemClear target_020b68d0
/* NAMES END */
#include "generated/message_command.h"
#include "wwdiy/ship_screen.h"

extern "C" {
void NNS_G2dCharCanvasInitForBG(CharCanvas *, u8 *, int, int, int),
    QueueCanvasToVram(CanvasSurface *, int, int);
extern u8 gFont[];
void HandleHelpTextColorTag(unsigned short, TagCallbackInfo *);
int GetUtf8SequenceLength(const char *),
    MeasureTextLine(void *, int, const char *, int);
void NNSi_G2dTextCanvasDrawTaggedText(TextCanvas *, int, int, int, const char *, TagCallback,
                     void *, Direction);
}

/* Draws a message into helpImage (24 x 3 characters, cleared to colour
 * 1): it wraps at a newline or when a character would pass x 192, lines 13
 * pixels apart, and handles the message tags (0x1A) with
 * HandleHelpTextColorTag. The text direction comes from the font. Then the
 * image is queued to VRAM (target 23, offset 0x6B00). */
extern "C" void DrawWrappedMessage(ShipScreen *ship, const char *text) {
  CharCanvas chars;
  TextCanvas canvas;
  TagCallbackInfo tag;
  char glyph[256];
  NNS_G2dCharCanvasInitForBG(&chars, ship->helpImage.pixels, 24, 3, MENU_CHAR_COLORMODE_16);
  canvas.characters = &chars;
  canvas.font = gFont;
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
          HandleHelpTextColorTag(*text, &tag);
          text = tag.next;
          continue;
        }
        int length = GetUtf8SequenceLength(text);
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
      MemClear(&dir, sizeof(dir));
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

      NNSi_G2dTextCanvasDrawTaggedText(&canvas, x, y, 2, glyph, HandleHelpTextColorTag, 0, dir);
      x += MeasureTextLine(gFont, 2, glyph, 0);
    }
  }
  QueueCanvasToVram(&ship->helpImage, 23, 0x6b00);
}
