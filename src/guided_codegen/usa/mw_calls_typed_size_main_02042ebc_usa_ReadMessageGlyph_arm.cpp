/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadMessageGlyph main_02042ebc_usa_ReadMessageGlyph
#define GetUtf8SequenceLength target_020011ec
/* NAMES END */
#include "src/guided_codegen/usa/message_command.h"
#include "wwdiy/menu_ui.h"

extern "C" int GetUtf8SequenceLength(const char *);

/* Reads the next character of a message into `glyph` (a UTF-8 sequence,
 * zero-terminated; empty at the end of the text) and returns the bytes
 * read. Tags before it (MESSAGE_TAG_START, a length byte, the tag) go to
 * `callback`, which may change `color` and fills `command`; reading stops
 * after a tag that set command->kind. */
extern "C" int ReadMessageGlyph(const char *text, char *glyph,
                                                  u8 *color,
                                                  MessageCommand *command,
                                                  TagCallback callback) {
  TagCallbackInfo tag;
  tag.next = text;
  tag.color = *color;
  tag.context = command;
  int consumed = 0;
  u8 ch;
  while ((ch = *(const u8 *)tag.next) != 0) {
    if (ch == MESSAGE_TAG_START) {
      ++tag.next;
      consumed += *(const u8 *)tag.next; /* the tag's length */
      callback(ch, &tag);
      if (command) {
        if (command->kind != MESSAGE_NO_COMMAND)
          break;
      }
    } else {
      unsigned length = GetUtf8SequenceLength(tag.next);
      if (length < MESSAGE_GLYPH_SIZE - 1) {
        for (unsigned i = 0; i < length; i++) {
          *glyph++ = *tag.next++;
          ++consumed;
        }
      }
      break;
    }
  }
  *glyph = 0;
  *color = tag.color;
  return consumed;
}
