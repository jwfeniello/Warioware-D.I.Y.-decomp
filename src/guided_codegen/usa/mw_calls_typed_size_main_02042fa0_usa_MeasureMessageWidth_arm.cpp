/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MeasureMessageWidth main_02042fa0_usa_MeasureMessageWidth
#define ReadMessageGlyph target_02042ebc
#define ParseMessage target_0200ba7c
#define gFont target_021a0a38
#define MeasureTextLine target_0200b678
/* NAMES END */
#include "src/guided_codegen/usa/message_command.h"

extern "C" {
int ReadMessageGlyph(const char *, char *, u8 *, MessageCommand *, TagCallback);
void ParseMessage(unsigned short, TagCallbackInfo *);
extern u8 gFont[];
int MeasureTextLine(const void *, int, const char *, const char **);
}

extern "C" int MeasureMessageWidth(const char *text,
                                                     int stopAtControl) {
  if (!text)
    return 0;
  char glyph[32];
  MessageCommand cmd;
  unsigned result = 0, current = 0;
  u8 color = 0;
  while (true) {
    cmd.kind = 0xffff;
    cmd.flag = 0;
    text += ReadMessageGlyph(text, glyph, &color, &cmd, ParseMessage);
    if (cmd.kind == 0xffff) {
      if (!*glyph)
        break;
      if (*glyph == 10)
        current = 0;
      current += MeasureTextLine(gFont, 2, glyph, 0);
      if (current > result)
        result = current;
    } else {
      int stop = 0;
      switch (cmd.kind) {
      case 1:
      case 2:
      case 4:
      case 6:
      case 10:
      case 12:
      case 15:
        stop = stopAtControl;
        break;
      case 8:
      case 9:
      case 11:
        if (cmd.value >= 2)
          stop = stopAtControl;
        break;
      case 13:
        if (cmd.value <= 3)
          stop = 1;
        break;
      case 5:
        stop = 1;
        break;
      case 0:
      case 3:
      case 7:
      case 14:
      case 16:
      case 17:
      case 18:
      case 19:
      case 20:
        break;
      }
      if (stop)
        break;
    }
  }
  return result;
}
