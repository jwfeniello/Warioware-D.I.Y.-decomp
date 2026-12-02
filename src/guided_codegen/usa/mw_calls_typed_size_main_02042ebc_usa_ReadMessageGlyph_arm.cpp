#include "src/guided_codegen/usa/message_command.h"

extern "C" int target_020011ec(const char *);

extern "C" int main_02042ebc_usa_ReadMessageGlyph(const char *text, char *glyph,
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
    if (ch == 26) {
      ++tag.next;
      consumed += *(const u8 *)tag.next;
      callback(ch, &tag);
      if (command) {
        if (command->kind != 0xffff)
          break;
      }
    } else {
      unsigned length = target_020011ec(tag.next);
      if (length < 31) {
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
