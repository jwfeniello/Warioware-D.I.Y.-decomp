/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CountMessageLines main_020430ec_usa_CountMessageLines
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

extern "C" int CountMessageLines(const char *text) {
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
      if (*glyph == 10) {
        if (current)
          ++result;
        current = 0;
      }
      current += MeasureTextLine(gFont, 2, glyph, 0);
    } else {
      int stop = 0;
      switch (cmd.kind) {
      case 13:
        if (cmd.value <= 3)
          stop = 1;
        break;
      case 0:
      case 5:
        stop = 1;
        break;
      }
      if (stop)
        break;
    }
  }
  if (current)
    ++result;
  return result;
}
