#include "src/guided_codegen/usa/message_command.h"

extern "C" {
int target_02042ebc(const char *, char *, u8 *, MessageCommand *, TagCallback);
void target_0200ba7c(unsigned short, TagCallbackInfo *);
extern u8 target_021a0a38[];
int target_0200b678(const void *, int, const char *, const char **);
}

extern "C" int main_020430ec_usa_CountMessageLines(const char *text) {
  if (!text)
    return 0;
  char glyph[32];
  MessageCommand cmd;
  unsigned result = 0, current = 0;
  u8 color = 0;
  while (true) {
    cmd.kind = 0xffff;
    cmd.flag = 0;
    text += target_02042ebc(text, glyph, &color, &cmd, target_0200ba7c);
    if (cmd.kind == 0xffff) {
      if (!*glyph)
        break;
      if (*glyph == 10) {
        if (current)
          ++result;
        current = 0;
      }
      current += target_0200b678(target_021a0a38, 2, glyph, 0);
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
