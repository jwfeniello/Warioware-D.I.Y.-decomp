/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MeasureMessageWidth main_02042fa0_usa_MeasureMessageWidth
#define gFont target_021a0a38
#define ReadMessageGlyph target_02042ebc
#define ParseMessage target_0200ba7c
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

/* The width in pixels of the widest line of a message (gFont, 2 pixels
 * between characters), up to its end or the first tag that changes the
 * balloon (BALLOON_TAG_SHOW_PANEL, BALLOON_TAG_BALLOON hide/show/open/
 * close). With `stopAtControl` it also stops at the tags that take time:
 * a pause, a delay, centring, a move, or a speaker command other than
 * hide/show. */
extern "C" int MeasureMessageWidth(const char *text,
                                                     int stopAtControl) {
  if (!text)
    return 0;
  char glyph[MESSAGE_GLYPH_SIZE];
  MessageCommand cmd;
  unsigned result = 0, current = 0;
  u8 color = 0;
  while (true) {
    cmd.kind = MESSAGE_NO_COMMAND;
    cmd.flag = 0;
    text += ReadMessageGlyph(text, glyph, &color, &cmd, ParseMessage);
    if (cmd.kind == MESSAGE_NO_COMMAND) {
      if (!*glyph)
        break;
      if (*glyph == MESSAGE_NEWLINE)
        current = 0;
      current += MeasureTextLine(gFont, 2, glyph, 0);
      if (current > result)
        result = current;
    } else {
      int stop = 0;
      switch (cmd.kind) {
      case BALLOON_TAG_WAIT_PRESS:
      case BALLOON_TAG_DELAY:
      case BALLOON_TAG_CENTER:
      case BALLOON_TAG_MOVE_PANEL:
      case BALLOON_TAG_MOVE_LEFT:
      case BALLOON_TAG_MOVE_RIGHT:
      case BALLOON_TAG_MOVE_BALLOON:
        stop = stopAtControl;
        break;
      case BALLOON_TAG_BOTH_SPEAKERS:
      case BALLOON_TAG_LEFT_SPEAKER:
      case BALLOON_TAG_RIGHT_SPEAKER:
        if (cmd.value >= BALLOON_SPEAKER_ENTER)
          stop = stopAtControl;
        break;
      case BALLOON_TAG_BALLOON:
        if (cmd.value <= BALLOON_CLOSE)
          stop = 1;
        break;
      case BALLOON_TAG_SHOW_PANEL:
        stop = 1;
        break;
      case BALLOON_TAG_CLEAR:
      case BALLOON_TAG_SPEED:
      case BALLOON_TAG_SPEAKER:
      case 14:
      case 16:
      case BALLOON_TAG_POINTER:
      case BALLOON_TAG_NEXT_ENTRY:
      case BALLOON_TAG_CALLBACK:
      case BALLOON_TAG_CALLBACK_2:
        break;
      }
      if (stop)
        break;
    }
  }
  return result;
}
