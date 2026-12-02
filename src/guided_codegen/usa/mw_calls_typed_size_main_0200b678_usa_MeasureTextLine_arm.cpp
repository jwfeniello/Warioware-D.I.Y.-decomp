typedef unsigned char u8;
typedef unsigned short u16;
struct Font {
  u16 *info;
  int (*next)(const u8 **);
};
extern "C" {
int target_0208a018(Font *, int);
signed char *target_0208a060(Font *, int);
}

extern "C" int main_0200b678_usa_MeasureTextLine(Font *font, int spacing,
                                                 const u8 *input,
                                                 const u8 **next) {
  const u8 *text = input;
  int width = 0;
  int (*read)(const u8 **) = font->next;
  int c;
  while ((c = read(&text)) != 0) {
    if (c == 10)
      break;
    if (c == 26) {
      text += *text - 1;
    } else {
      int glyph = target_0208a018(font, c);
      if (glyph == 65535)
        glyph = font->info[1];
      width += spacing + target_0208a060(font, glyph)[2];
    }
  }
  if (next)
    *next = c == 10 ? text : 0;
  if (width > 0)
    width -= spacing;
  return width;
}
