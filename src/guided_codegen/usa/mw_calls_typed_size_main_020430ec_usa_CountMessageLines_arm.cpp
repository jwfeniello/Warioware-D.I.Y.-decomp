/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CountMessageLines main_020430ec_usa_CountMessageLines
#define ReadMessageGlyph target_02042ebc
#define ParseMessage target_0200ba7c
#define gFont target_021a0a38
#define MeasureTextLine target_0200b678
/* NAMES END */
#include "src/guided_codegen/usa/message_command.h"
#include "wwdiy/menu_ui.h"

extern "C" {
int ReadMessageGlyph(const char *, char *, u8 *, MessageCommand *, TagCallback);
void ParseMessage(unsigned short, TagCallbackInfo *);
extern u8 gFont[];
int MeasureTextLine(const void *, int, const char *, const char **);
}

/* The number of non-empty lines of a message up to its end, a clear
 * (BALLOON_TAG_CLEAR), BALLOON_TAG_SHOW_PANEL or a BALLOON_TAG_BALLOON
 * hide/show/open/close. */
extern "C" int CountMessageLines(const char *text) {
  if (!text)
    return 0;
  char glyph[MESSAGE_GLYPH_SIZE];
  MessageCommand cmd;
  unsigned result = 0, current = 0; /* lines, width of the line */
  u8 color = 0;
  while (true) {
    cmd.kind = MESSAGE_NO_COMMAND;
    cmd.flag = 0;
    text += ReadMessageGlyph(text, glyph, &color, &cmd, ParseMessage);
    if (cmd.kind == MESSAGE_NO_COMMAND) {
      if (!*glyph)
        break;
      if (*glyph == MESSAGE_NEWLINE) {
        if (current)
          ++result;
        current = 0;
      }
      current += MeasureTextLine(gFont, 2, glyph, 0);
    } else {
      int stop = 0;
      switch (cmd.kind) {
      case BALLOON_TAG_BALLOON:
        if (cmd.value <= BALLOON_CLOSE)
          stop = 1;
        break;
      case BALLOON_TAG_CLEAR:
      case BALLOON_TAG_SHOW_PANEL:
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
